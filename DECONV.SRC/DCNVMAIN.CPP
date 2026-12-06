/* 
 *	ree_anal - RARE EARTH ELEMENT ANALYSIS PROGRAM
 *
 *	Does the least squares deconvolution of the masses
 *	from FIRST_REE_MASS to LAST_REE_MASS into as many
 *	components and oxides that it can.
 *
 *	The basic algorithm and most of the data given here
 *	are from publications by Dr. Ernst Zinner and others
 *	(including myself).
 *
 *	This set of programs was origionally written under
 *	Ultrix-11 (Modified Unix Version-7).
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	By Albert J. Fahey		Oct. 1986
 *
 *		WASHINGTON UNIVERSITY ION PROBE GROUP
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

//int DcnvMain(char *infile, char *outfile, float *Chi, float *F)
int DcnvMain(CWinreeDoc *pDoc)
{
int i;
int	nfiles=0,
	n_r_masses, 
	n_t_masses, 
	n_cols;      
char	errbuf[BUFSIZ];
header	info;
data	R[N_ROWS], 
	T[N_ROWS];
results	I[N_COLS];
oxide	O; 
double	a[N_ROWS][N_COLS],
	chi, 
	chi_sqr;
FILE	*fp;

pDoc->ShowDiag("In dcvnmain!");

if((fp=fopen(pDoc->m_RawFile,"r"))!=0)	/* Read the data. */
	{ 
	pDoc->ShowDiag("Reading the raw data!");

	info = GetRawData(fp,R,T,I,a,&n_r_masses,&n_t_masses);
	fclose(fp);
	if(info.ErrorFlag != FILE_OK)
		{ return(COUNTS_ERROR);	}
	n_cols = info.columns;

	pDoc->ShowDiag("Reading the oxide to element ratios!");

	O = getoxides(info.type); /* Read Oxide to Element ratios. */
	if(O.ErrorFlag != FILE_OK)
		{ return(COUNTS_ERROR);	}		
	}
else	{
	sprintf(errbuf,"Cannot open file \"%s\"\n",pDoc->m_RawFile);
	AfxMessageBox(errbuf,MB_OK,0);
	return(COUNTS_ERROR);
	}

/*
 *	Do the deconvolution in three iterations.
 */                                                       
pDoc->ShowDiag("1st pass deconvolution!");
if((chi = dcnv_1(n_r_masses,n_cols,R,a,I,O)) > 0)
	{ chi_sqr = chi; }
else
	{ return(COUNTS_ERROR);	}

pDoc->ShowDiag("2nd pass deconvolution!");
if((chi = dcnv_2(n_r_masses,n_cols,R,a,I,O)) > 0)
	{ chi_sqr = chi; } 
else
	{ return(COUNTS_ERROR);	}

pDoc->ShowDiag("3rd pass deconvolution!");
if((chi = dcnv_3(n_r_masses,n_cols,R,a,I,O)) > 0) 
	{ chi_sqr = chi; }
else                             
	{ return(COUNTS_ERROR);	}
/*
 *	write the results into a file for the next program.
 */
if((fp=fopen(pDoc->m_CountsFile,"w"))==0)
	{
	sprintf(errbuf,"Cannot create output file \"%s\"\n",pDoc->m_CountsFile);
	AfxMessageBox(errbuf,MB_OK,0);
	return(COUNTS_ERROR);
	}
	
fprintf(fp,"File: %s\n",pDoc->m_RawFile);         
fprintf(fp,"Type: %s\n",info.type);   
fprintf(fp,"%.1f ppmw %s\n",info.ref_abund*10000,info.ref);
fprintf(fp,"%s\n",info.date);
fprintf(fp,"%s\n",info.sample);

for(i=0;i<n_t_masses;i++)
	{ fprintf(fp,"%.0f\t%10.2f\t%7.2f\n",
		T[i].mass, T[i].C, T[i].sigma); }
for(i=0;i<n_cols;i++)
	{ fprintf(fp,"%-4s\t%10.2f\t%7.2f\n",
		I[i].name, I[i].counts, I[i].error); }

pDoc->m_Chi = (float)chi_sqr/(n_r_masses-n_cols);
pDoc->m_OxideFactor = (float)I[n_cols].counts;
fprintf(fp,"Reduced Chi Squared =\t%g\n",chi_sqr/(n_r_masses-n_cols));
fprintf(fp,"Oxide Factor =\t%g\n",I[n_cols].counts);
fclose(fp);            
return(COUNTS_OK);
}

