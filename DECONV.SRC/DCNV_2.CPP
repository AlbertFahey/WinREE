/*
 *	dcnv_2		second pass REE deconvolution.
 *
 *		This function inverts the matrix from:
 *			mass 155 -> 169 
 *		and for the species:
 *			Gd, Tb, Dy, Er, Ho, Tm, F (oxide factor).
 *		The oxide factor (F) is fit to the oxide/element
 *		ratio pattern of:
 *			LaO, CeO, PrO, NdO, SmO, EuO.
 *
 *		This step in the deconvolution allows a better
 *		determination of Gd, and Tb so that their oxide
 *		contributions (computed in dcnv_3) can be better
 *		accessed.
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	AUTHOR:	Albert J. Fahey		Oct. 1987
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

double	dcnv_2(int n_rows,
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
double	C_La, C_Ce, C_Pr, C_Nd, C_Sm, C_Eu, F;		/* Counts */
double	S_La, S_Ce, S_Pr, S_Nd, S_Sm, S_Eu, F_sigma;	/* Errors */

j=0;
for(i=0;i<n_cols;i++)		/* Search through the data for */
	{			/* the species of interest for `F'. */
	switch(I[i].name[0])
		{
		case 'L':	/* Lanthanum */
			if(I[i].name[1]=='a' && I[i].name[2] == '\0')
				{ C_La = I[i].counts; S_La = I[i].error; }
			break;
		case 'C':	/* Cerium */
			if(I[i].name[1]=='e' && I[i].name[2] == '\0')
				{ C_Ce = I[i].counts; S_Ce = I[i].error; }
			break;
		case 'P':	/* Praseodymium */
			if(I[i].name[1]=='r' && I[i].name[2] == '\0')
				{ C_Pr = I[i].counts; S_Pr = I[i].error; }
			break;
		case 'N':	/* Neodymium */
			if(I[i].name[1]=='d' && I[i].name[2] == '\0')
				{ C_Nd = I[i].counts; S_Nd = I[i].error; }
			break;
		case 'S':	/* Samarium */
			if(I[i].name[1]=='m' && I[i].name[2] == '\0')
				{ C_Sm = I[i].counts; S_Sm = I[i].error; }
			break;
		case 'E':	/* Europium */
			if(I[i].name[1]=='u' && I[i].name[2] == '\0')
				{ C_Eu = I[i].counts; S_Eu = I[i].error; }
			break;
		}
	}

j=0;
for(i=0;i<n_cols;i++)		/* Find the matrix elements for */
	{			/* the inversion (i.e. where to */
	switch(I[i].name[0])	/* put the results.) */
		{
		case 'G':	/* Gadolinium */
			if(I[i].name[1]=='d' && I[i].name[2] == '\0')
				{ col[j]=i; j++; }
			break;
		case 'T':	/* Terbium */
			if(I[i].name[1]=='b' && I[i].name[2] == '\0')
				{ col[j]=i; j++; }
			if(I[i].name[1]=='m' && I[i].name[2] == '\0')
				{ col[j]=i; j++; }
			break;
		case 'D':	/* Dysprosium */
			if(I[i].name[1]=='y' && I[i].name[2] == '\0')
				{ col[j]=i; j++; }
			break;
		case 'H':	/* Holmium */
			if(I[i].name[1]=='o' && I[i].name[2] == '\0')
				{ col[j]=i; j++; }
			break;
		case 'E':	/* Erbium */
			if(I[i].name[1]=='r' && I[i].name[2] == '\0')
				{ col[j]=i; j++; }
			break;
		}
	}
col[j] = n_cols;		/* Colunm for the oxide factor. */
n_n_cols = j+1;			/* Number of new colunms. */

j=0;
for(i=0;i<n_rows;i++)		/* Find the correct rows. */
	{ if(R[i].mass >= P2_LOMASS && R[i].mass <= P2_HIMASS) 
		{ row[j] = i; j++; } }
n_n_rows = j;			/* Number of new rows. */

for(i=0;i<n_rows;i++)		/* Form the matrix elements */
	{			/* for the oxide factor column. */
	switch((int)R[i].mass)
		{
		case 155:
			a[i][n_cols] = O.La*0.9991*C_La;
			break;
		case 156:
			a[i][n_cols] = O.Ce*0.8850*C_Ce;
			break;
		case 157:
			a[i][n_cols] = O.Pr*1.0000*C_Pr;
			break;
		case 158:
			a[i][n_cols] = O.Ce*0.111*C_Ce +
					O.Nd*0.271*C_Nd;
			break;
		case 159:
			a[i][n_cols] = O.Nd*0.122*C_Nd;
			break;
		case 160:
			a[i][n_cols] = O.Nd*0.238*C_Nd +
					O.Sm*0.031*C_Sm;
			break;
		case 161:
			a[i][n_cols] = O.Nd*0.083*C_Nd;
			break;
		case 162:
			a[i][n_cols] = O.Nd*0.172*C_Nd;
			break;
		case 163:
			a[i][n_cols] = O.Sm*0.150*C_Sm;
			break;
		case 164:
			a[i][n_cols] = O.Sm*0.112*C_Sm +
					O.Nd*0.057*C_Nd;
			break;
		case 165:
			a[i][n_cols] = O.Sm*0.138*C_Sm;
			break;
		case 166:
			a[i][n_cols] = O.Sm*0.074*C_Sm +
					O.Nd*0.056*C_Nd;
			break;
		case 167:
			a[i][n_cols] = O.Eu*0.478*C_Eu;
			break;
		case 168:
			a[i][n_cols] = O.Sm*0.267*C_Sm;
			break;
		case 169:
			a[i][n_cols] = O.Eu*0.522*C_Eu;
			break;
		}
	}

for(i=0;i<n_n_cols;i++)		 /* Compute the least squares solution. */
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
	sprintf(errbuf,"2nd pass: ERROR, zero determinant of b[*]\n"); 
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
	for(k=0;k<n_n_cols;k++)
		I[col[j]].counts += b[k][j]*B[k];
	dummy = (double) 0.0;
	for(i=0;i<n_n_rows;i++)
		{
		sum_ab=(double) 0.0;
		for(k=0;k<n_n_cols;k++) 
			sum_ab += b[k][j]*a[row[i]][col[k]];
		dummy += sq(sum_ab)/sq(R[row[i]].sigma);
		}
	I[col[j]].error = sqrt(dummy);
	}

if(I[n_cols].counts < 0) {  I[n_cols].counts=0; }
F = I[n_cols].counts; F_sigma = I[n_cols].error;

for(i=0;i<n_cols;i++)		/* Now replace the results */
	{			/* in the I[] structure. */
	switch(I[i].name[0])	/* Search for the species. */
		{
		case 'L':	/* Lanthanum Oxide */
			if(I[i].name[1]=='a' && I[i].name[2] == 'O')
				{ 
				I[i].counts = O.La*F*C_La;
				I[i].error = sqrt(sq(O.La*F_sigma*C_La) +
						sq(O.La*F*S_La));
				}
			break;
		case 'C':	/* Cerium Oxide */
			if(I[i].name[1]=='e' && I[i].name[2] == 'O')
				{ 
				I[i].counts = O.Ce*F*C_Ce; 
				I[i].error = sqrt(sq(O.Ce*F_sigma*C_Ce) +
						sq(O.Ce*F*S_Ce));
				}
			break;
		case 'P':	/* Praseodymium Oxide */
			if(I[i].name[1]=='r' && I[i].name[2] == 'O')
				{ 
				I[i].counts = O.Pr*F*C_Pr; 
				I[i].error = sqrt(sq(O.Pr*F_sigma*C_Pr) +
						sq(O.Pr*F*S_Pr));
				}
			break;
		case 'N':	/* Neodymium Oxide */
			if(I[i].name[1]=='d' && I[i].name[2] == 'O')
				{ 
				I[i].counts = O.Nd*F*C_Nd; 
				I[i].error = sqrt(sq(O.Nd*F_sigma*C_Nd) +
						sq(O.Nd*F*S_Nd));
				}
			break;
		case 'S':	/* Samarium Oxide */
			if(I[i].name[1]=='m' && I[i].name[2] == 'O')
				{ 
				I[i].counts = O.Sm*F*C_Sm; 
				I[i].error = sqrt(sq(O.Sm*F_sigma*C_Sm) +
						sq(O.Sm*F*S_Sm));
				}
			break;
		case 'E':	/* Europium Oxide */
			if(I[i].name[1]=='u' && I[i].name[2] == 'O')
				{ 
				I[i].counts = O.Eu*F*C_Eu; 
				I[i].error = sqrt(sq(O.Eu*F_sigma*C_Eu) +
						sq(O.Eu*F*S_Eu));
				}
			break;
		}
	}

chi_sqr = (double) 0.0;
for(i=0;i<n_rows;i++)		/* Compute the chi squared. */
	{
	sum_aI = (double) 0.0;
	for(j=0;j<n_cols;j++) sum_aI += a[i][j]*I[j].counts;
	chi_sqr += sq((R[i].C - sum_aI)/R[i].sigma);
	}
return(chi_sqr);
}

