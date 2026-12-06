/* 
 *	norm [-f std_file] [file]
 *		NORM normalizes an input file (or stdin) of abundances
 *		of elements to a standard set of abundances.
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	By Albert J. Fahey		Oct. 1986
 *		WASHINGTON UNIVERSITY ION PROBE GROUP
 */
#include <math.h>      
#include <stdio.h>
#include <io.h>
#include <afxwin.h>			// MFC core and standard components
#include <afxext.h> 		// MFC extensions (including VB)
#include "../winree/resource.h"
#include "../winree/AnalysisDialog.h"
#include "../winree/DiagnosticDialog.h"
#include "../winree/winredoc.h"
#include "../Deconv.src/DcnvDefs.h"
#include "../Ree_Abun.src/AbunDefs.h"
#include "NormDefs.h"

//int NormMain(char *ppmFile, char *NormFile, char *std_file)
int NormMain(CWinreeDoc *pDoc)
{
int i, j;
int	n_elements,
	n_standards;
char	date[80], 
	sample[200],
	err_buf[BUFSIZ],
	theFile[BUFSIZ];
ppmData	rawData[MAX];
standard CI[MAX];
FILE	*ifp, *ofp;

if((ifp=fopen(pDoc->m_ppmFile,"r"))==0)
	{
	sprintf(err_buf,"Cannot open file \"%s\"\n",pDoc->m_ppmFile);
	AfxMessageBox(err_buf,MB_OK,0);
	return(FILE_ERROR);
	}

n_elements = GetppmData(ifp,rawData,date,sample);
fclose(ifp);

sprintf(theFile,"%s\\%s",DATA_DIR,pDoc->m_StdFile);
if(access(theFile,0)!=NULL || access(theFile,4)!=NULL)
	{
	sprintf(err_buf,"Cannot access standards file \"%s\"\n",theFile);
	AfxMessageBox(err_buf,MB_OK,0);
	return(FILE_ERROR);
	}
else
	{ ifp=fopen(theFile,"r"); }

n_standards = getchond(ifp,CI);
fclose(ifp);
                         
if((ofp = fopen(pDoc->m_NormFile,"w")) == 0)
	{
	sprintf(err_buf,"%s: Cannot open file \"%s\"\n",pDoc->m_NormFile);
	AfxMessageBox(err_buf,MB_OK,0);
	return(FILE_ERROR);
	}
//	Now write the data into a file.	                         
fprintf(ofp,"%s\n",date);
fprintf(ofp,"%s\n",sample);
for(i=0;i<n_elements;i++)
	{
	for(j=0;j<n_standards;j++)
		{
		if(strcmp(CI[j].name,rawData[i].species) == 0)
			{
			fprintf(ofp,"%-3s\t%11.4f\t%11.4f\n",
				rawData[i].species,
				rawData[i].abund/CI[j].ppm,
				rawData[i].error/CI[j].ppm);
			}
		}
	}
fclose(ofp);                                                           
return(NORM_OK);
}
