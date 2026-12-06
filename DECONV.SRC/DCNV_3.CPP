/*
 *	dcnv_3		Third pass for the REE deconvolution.
 *
 *		This function does the final iteration for
 *		the determination of the REE.  It subtracts
 *		the contributions from:
 *			SmO, GdO, and TbO
 *		from the masses:
 *			170 -> 176,
 *		employing the `F' factor previously calulated.
 *		Then it deconvolves the matrix from mass:
 *			170 -> 179
 *		into the species:
 *			Yb, Lu, Hf, and DyO.
 *		(ErO is neglected.)
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	AUTHOR: Albert J. Fahey		Oct, 1987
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

double theIndChi[N_ROWS];
int    theNChi, theMass[N_ROWS];


double	dcnv_3(int n_rows, 
	       int n_cols,
	       data R[], 
	       double a[][N_COLS],
	       results I[], 
	       oxide O)
{
int i, j, k;
extern	int verbose; 
char	errbuf[BUFSIZ];
int	row[N_ROWS], col[N_COLS], n_n_rows, n_n_cols;
double	B[N_COLS], b[N_COLS][N_COLS],
	dummy, chi_sqr, sum_aI, sum_ab;
double	C_Gd, C_Tb, C_Sm, F=I[n_cols].counts; 
extern double theIndChi[N_ROWS];
extern int theNChi;
extern int theMass[N_ROWS];

j=0;
for(i=0;i<n_cols;i++)		/* Find the intensities for the */
	{			/* species to be subtracted. */
	switch(I[i].name[0])
		{
		case 'G':	/* Gadolinium */
			if(I[i].name[1]=='d' && I[i].name[2] == '\0')
				{ C_Gd = I[i].counts; }
			break;
		case 'T':	/* Terbium */
			if(I[i].name[1]=='b' && I[i].name[2] == '\0')
				{ C_Tb = I[i].counts; }
			break;
		case 'S':	/* Samarium */
			if(I[i].name[1]=='m' && I[i].name[2] == '\0')
				{ C_Sm = I[i].counts; }
			break;
		}
	}

j=0;
for(i=0;i<n_cols;i++)		/* Find the colunms that contain */
	{			/* the species to be deconvolved. */
	switch(I[i].name[0])
		{
		case 'Y':	/* Ytterbium */
			if(I[i].name[1]=='b' && I[i].name[2] == '\0')
				{ col[j]=i; j++; }
			break;
		case 'L':	/* Lutetium */
			if(I[i].name[1]=='u' && I[i].name[2] == '\0')
				{ col[j]=i; j++; }
			break;
		case 'H':	/* Hafnium */
			if(I[i].name[1]=='f' && I[i].name[2] == '\0')
				{ col[j]=i; j++; }
			break;
		case 'D':	/* Dysprosium Oxide */
			if(I[i].name[1]=='y' && I[i].name[2] == 'O')
				{ col[j]=i; j++; }
			break;
		}
	}
n_n_cols = j;			/* Number of new colunms. */

j=0;
for(i=0;i<n_rows;i++)		/* Find the correct rows. */
	{ if(R[i].mass >= P3_LOMASS && R[i].mass <= P3_HIMASS) 
		{ row[j] = i; j++; } }
n_n_rows = j;			/* Number of new rows. */

if(n_n_cols == 0 || n_n_rows == 0) 
	{ 
	// sprintf(errbuf,
	//	"3rd pass not done!: n_n_cols = %d n_n_rows = %d",
	//	n_n_cols, n_n_rows); 
	// AfxMessageBox(errbuf,MB_OK,0);
	chi_sqr = (double) 0.0;
	theNChi = n_rows;
	for(i=0;i<n_rows;i++)
		{
		sum_aI = (double) 0.0;
		for(j=0;j<n_cols;j++) sum_aI += a[i][j]*I[j].counts;
		theIndChi[i] = (int)sq((R[i].C - sum_aI)/R[i].sigma);
		theMass[i] = (int)R[i].mass;
		chi_sqr += sq((R[i].C - sum_aI)/R[i].sigma);
		}
	return(chi_sqr);
	}

for(i=0;i<n_rows;i++)		/* Now subtract the oxide contributions */
	{			/* from SmO, GdO, and TbO. */
	switch((int)R[i].mass)
		{
		case 170:
			R[i].C -= O.Gd*F*0.0220*C_Gd +
				  O.Sm*F*0.2280*C_Sm;
			break;
		case 171:
			R[i].C -= O.Gd*F*0.1490*C_Gd;
			break;
		case 172:
			R[i].C -= O.Gd*F*0.2060*C_Gd;
			break;
		case 173:
			R[i].C -= O.Gd*F*0.1570*C_Gd;
			break;
		case 174:
			R[i].C -= O.Gd*F*0.2470*C_Gd;
			break;
		case 175:
			R[i].C -= O.Tb*F*1.0000*C_Tb;
			break;
		case 176:
			R[i].C -= O.Gd*F*0.2170*C_Gd;
			break;
		}
	}

for(i=0;i<n_n_cols;i++)		 /* Compute the least squares solution */
	{
	for(j=0;j<n_n_cols;j++)
		{
		b[i][j] = (double)0.0;
		for(k=0;k<n_n_rows;k++)
			{ b[i][j] += a[row[k]][col[i]]*a[row[k]][col[j]]/
				sq(R[row[k]].sigma); }
		}
	}

if(matinv(n_n_cols,b) == 0.0)		/* puts inv(b[*]) into b[*] */
	{ 
	sprintf(errbuf,"3rd pass: ERROR, zero determinant of b[*]\n"); 
	AfxMessageBox(errbuf,MB_OK,0);
	return(DCNV_ERROR);
	}

for(j=0;j<n_n_cols;j++)
	{
	B[j] = (double) 0.0;
	for(k=0;k<n_n_rows;k++)
		B[j] += R[row[k]].C*a[row[k]][col[j]]/sq(R[row[k]].sigma);
	}

for(j=0;j<n_n_cols;j++)	
	{
	I[col[j]].counts = (double) 0.0; 
	for(k=0;k<n_n_cols;k++)		/* Compute species intensities. */
		I[col[j]].counts += b[k][j]*B[k];
	dummy = (double) 0.0;
	for(i=0;i<n_n_rows;i++)		/* Compute errors. */
		{
		sum_ab=(double) 0.0;
		for(k=0;k<n_n_cols;k++) 
			sum_ab += b[k][j]*a[row[i]][col[k]];
		dummy += sq(sum_ab)/sq(R[row[i]].sigma);
		}
	I[col[j]].error = sqrt(dummy);
	}

chi_sqr = (double) 0.0;
theNChi = n_rows;
for(i=0;i<n_rows;i++)
	{
	sum_aI = (double) 0.0;
	for(j=0;j<n_cols;j++) sum_aI += a[i][j]*I[j].counts;
	theIndChi[i] = sq((R[i].C - sum_aI)/R[i].sigma);
	theMass[i] = (int)(R[i].mass + 0.5);
	chi_sqr += sq((R[i].C - sum_aI)/R[i].sigma);
	}
return(chi_sqr);
}

