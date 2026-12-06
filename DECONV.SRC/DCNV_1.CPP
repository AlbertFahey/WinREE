/*
 *		deconv_1(n_rows,n_cols,R,a,I)
 *
 *	Computes the 1st deconvolution of the REE signals.
 *	It does the direct inversion of the entire matrix
 *	without any oxide corrections for GdO and TbO.
 *
 *	Function returns the reduced chi squared of the fit.
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	Albert J. Fahey				Sept. 1987 
 *
 *	Modified for C++ and MS-windows.	June, 1993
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


double dcnv_1(int n_rows,int n_cols,data R[],double a[][N_COLS],results I[],oxide O)
{
int i, j, k;
extern	int verbose; 
char	errbuf[BUFSIZ];
double	B[N_COLS], b[N_COLS][N_COLS],
	dummy, chi_sqr, sum_aI, sum_ab;

for(i=0;i<n_cols;i++)	 	/* Form the b[][] matrix */
	{			/* (see REE notes.) */
	for(j=0;j<n_cols;j++)
		{
		b[i][j] = (double)0.0;
		for(k=0;k<n_rows;k++)
			{ b[i][j] += a[k][i]*a[k][j]/sq(R[k].sigma); }
		}
	}

if(matinv(n_cols,b) == 0.0)	/* puts inv(b[*][*]) into b[*][*] */
	{ 
	sprintf(errbuf,"1st pass: ERROR, zero determinant of b[*][*]\n");
	AfxMessageBox(errbuf,MB_OK,0);
	return(DCNV_ERROR);
	}

for(j=0;j<n_cols;j++)		/* Form the B[] vector (again */
	{			/* see the REE notes.) */
	B[j] = (double) 0.0;
	for(k=0;k<n_rows;k++)
		{ B[j] += R[k].C*a[k][j]/sq(R[k].sigma); }
	}

for(j=0;j<n_cols;j++)	
	{
	I[j].counts = (double) 0.0; 
	for(k=0;k<n_cols;k++)		/* Compute the species intensities. */
		{ I[j].counts += b[k][j]*B[k]; }
	dummy = (double) 0.0;
	for(i=0;i<n_rows;i++)		/* Compute the errors. */
		{
		sum_ab=(double) 0.0;
		for(k=0;k<n_cols;k++) { sum_ab += b[k][j]*a[i][k]; }
		dummy += sq(sum_ab)/sq(R[i].sigma);
		}
	I[j].error = sqrt(dummy);
	}
chi_sqr = (double) 0.0;
for(i=0;i<n_rows;i++)			/* Compute the chi squared. */
	{
	sum_aI = (double) 0.0;
	for(j=0;j<n_cols;j++) { sum_aI += a[i][j]*I[j].counts; }
	chi_sqr += sq((R[i].C - sum_aI)/R[i].sigma);
	}
return(chi_sqr);
}
