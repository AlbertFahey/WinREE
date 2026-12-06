/*
 *	dcnv_trace:	reads data from the file TE_DIR/TE_FILE
 *		and compares it to a list of masses and
 *		count rates (with errors) to determine the
 *		species count rate from the given mass(es) in
 *		the above mentioned data file.  The data file
 *		often has more than one mass for a given species
 *		listed.  The mass chosen for the determination of
 *		the species count rate is selected from the list
 *		of masses in order of increasing preference from
 *		left to right. 
 *
 *		FOR EXAMPLE:
 *		Say that the data file TE_DIR/TE_FILE has the
 *		entry:
 *			Ti	2
 *			49-5.50 47-7.30
 *		If masses 47 and 49 are present in 
 *		the T[] structure, mass 47 will be used
 *		for the computation of the Ti concentration.
 *		If only mass 49 is present, it will be used, or
 *		if only mass 47 is present, then it will be used.
 *
 *		An attempt is made to deconvolve masses
 *		40, 42, 44, 45, 46, 47, and 48 into 
 *		MgO, Ca, SiO, Ti, and Sc if all of these
 *		masses are present.
 *		
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *		
 *	AUTHOR: Albert J. Fahey		Oct. 1987
 */
#include <stdio.h>
#include <math.h> 
#include <afxwin.h>			// MFC core and standard components
#include <afxext.h> 		// MFC extensions (including VB)
#include "../winree/resource.h"
#include "../winree/AnalysisDialog.h"
#include "../winree/DiagnosticDialog.h"
#include "../winree/winredoc.h"
#include "../Deconv.src/DcnvDefs.h"
#include "../Ree_Abun.src/AbunDefs.h"

double dcnv_trace(data T[],results Tr[],header info,int *n_te)
{
int i, j, k;
extern	int verbose;
char	symbol[5], file[MAXNAMLEN],
	err_buf[BUFSIZ];
double	abund, ref_counts, chi_sqr;
int 	flag, selected, line=0,
	ms, n_isotopes, n_t_masses = *n_te;
FILE	*fp;

sprintf(file,"%s/%s",TE_DIR,TE_FILE);

if((fp=fopen(file,"r"))==0)	
	{
	sprintf(err_buf,"Cannot open file %s\n",file);
	AfxMessageBox(err_buf,MB_OK,0);
	return((double)FILE_ERROR);
	}

i=0; selected = FALSE;
while((flag=fscanf(fp,"%s %d",symbol,&n_isotopes)) != EOF)
	{
	if(flag == NULL)
		{
		sprintf(err_buf,"Data read error, file: %s line: %d",file,line+1);
		AfxMessageBox(err_buf,MB_OK,0);
		return((double)FILE_ERROR);
		} else	{ line += 2; }

	for(j=0;j<n_isotopes;j++)
		{
		if(fscanf(fp,"%d-%lf",&ms,&abund) == NULL)
			{
			sprintf(err_buf,"Data read error, file: %s line: %d",file,line+1);
			AfxMessageBox(err_buf,MB_OK,0);
			return((double)FILE_ERROR);
			}
		for(k=0;k<*n_te;k++)
			{
			if(ms == (int)T[k].mass)
				{
				strcpy(Tr[i].name,symbol);
				Tr[i].counts = T[k].C/(abund/100);
				Tr[i].error = T[k].sigma/(abund/100);
				selected = TRUE;
				}
			}
		}
	if(selected)
		{ i++; selected = FALSE; }
	}
*n_te = i;

/*
 *	Try to deconvolve the selected mass region
 *	from 40 -> 48 into MgO, Ca, etc.
 */
chi_sqr = select_dcnv(T,Tr,n_t_masses,*n_te);
for(i=0;i<*n_te;i++)
	{
	if(instring(Tr[i].name,info.ref_name) > 0)
			{ ref_counts = Tr[i].counts; }
	}
return (ref_counts);
}
