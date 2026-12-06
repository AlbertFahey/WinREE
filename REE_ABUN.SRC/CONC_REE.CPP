/* 
 *	conc_ree:	converts elemental count rates
 *		into (ppm wt) abundances with the
 *		following formula:
 *
 *				   ELEMENT_ION
 *		[ELEMENT] = Sf * --------------- * [REF_OXIDE]
 *				  REFERENCE_ION
 *
 *		(for both REE and other elements).  The "Sf" 
 *		are sensitivity factors that are contained in
 *		a file.  The file's name is derived from the
 *		mineral type and reference oxide name (e.g.
 *		hibonite.CaO, or oxide.TiO2.)
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	AUTHOR:	Albert J. Fahey		Oct, 1987
 */
#include <stdio.h>
#include <math.h>         
#include <io.h> 
#include <afxwin.h>			// MFC core and standard components
#include <afxext.h> 		// MFC extensions (including VB)
#include "../winree/resource.h"
#include "../winree/AnalysisDialog.h"
#include "../winree/DiagnosticDialog.h"
#include "../winree/winredoc.h"
#include "../Deconv.src/DcnvDefs.h"
#include "../Ree_Abun.src/AbunDefs.h"

int conc_ree(results R[], results Tr[], header info, 
	     int n_ree,int n_te, double ref_counts, char *OutFile)
{
int i;
extern int CreateStandard;
int	flag, line=0;
char	symbol[5], err_buf[BUFSIZ],
	InFile[BUFSIZ];
double	Sf;
FILE	*ifp, *ofp;

/* 
 *	Form the filename and see if it exists.
 */
if(CreateStandard)
	{ sprintf(InFile,"%s\\unity",SF_DIR); }
else
	{ sprintf(InFile,"%s\\%s.%s",SF_DIR,info.type,info.ref_name); }
if(access(InFile,4) != 0)
	{							 
	sprintf(err_buf,
		"\"%s.%s\" is an unknown mineral type.\n",
		info.type,info.ref_name);
	AfxMessageBox(err_buf,MB_OK,0);
	return(ABUN_ERROR);
	}

if((ifp=fopen(InFile,"r"))==0)
	{ 
	sprintf(err_buf,"Cannot open file \"%s\".\n",InFile); 
	AfxMessageBox(err_buf,MB_OK,0);
	return(ABUN_ERROR);
	}

if(ref_counts <= 0.0)
	{ 
	sprintf(err_buf,"ERROR: %s reference counts = %g\n",info.ref_name,ref_counts);
	AfxMessageBox(err_buf,MB_OK,0);
	return(ABUN_ERROR);
	}

if((ofp=fopen(OutFile,"w")) == 0)
	{
	sprintf(err_buf,"ERROR: cannot open file \"%s\" for output!",OutFile);
	AfxMessageBox(err_buf,MB_OK,0);
	return(ABUN_ERROR);
	}
	
fprintf(ofp,"%s\n",info.date);
fprintf(ofp,"%s\n",info.sample);


while((flag=fscanf(ifp,"%s %lf\n",symbol,&Sf)) != EOF)
	{
	if(flag == NULL)
		{ 
		sprintf(err_buf,"Data read error, file:\"%s\" lin: %d",
			InFile,line+1);
		AfxMessageBox(err_buf,MB_OK,0);
		return(ABUN_ERROR);
		} else { line ++; }
	for(i=0;i<n_te;i++)
		{
		if(strcmp(Tr[i].name,symbol) == 0)
			{
			fprintf(ofp,"%s\t%10.3f\t%10.3f\n",
				Tr[i].name,
				Sf*Tr[i].counts*info.ref_abund/ref_counts,
				Sf*Tr[i].error*info.ref_abund/ref_counts);
			}
		}
	for(i=0;i<n_ree;i++)
		{
		if(strcmp(R[i].name,symbol) == 0)
			{
			fprintf(ofp,"%s\t%10.3f\t%10.3f\n",
				R[i].name,
				Sf*R[i].counts*info.ref_abund/ref_counts,
				Sf*R[i].error*info.ref_abund/ref_counts);
			}
		}       
	}                                   
fclose(ifp);
fclose(ofp);
return(n_te+n_ree);
}
