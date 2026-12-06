/*
 *	select_dcnv:	does a deconvolution of the masses
 *		enumerated in the Mass[] array into the
 *		components that are given in the structure
 *		of type "col" called " compnt[].  The 
 *		deconvolution is only done if there are
 *		N_SPECIES components and N_MASSES masses
 *		in the data file from that mass region.
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	AUTHOR: Albert J. Fahey		October, 1987
 */
#include <stdio.h>
#include <math.h>
#include <ctype.h>
#include <afxwin.h>			// MFC core and standard components
#include <afxext.h> 		// MFC extensions (including VB)
#include "../winree/resource.h"
#include "../winree/AnalysisDialog.h"
#include "../winree/DiagnosticDialog.h"
#include "../winree/winredoc.h"
#include "../Deconv.src/DcnvDefs.h"
#include "../Ree_Abun.src/AbunDefs.h"

struct col { 
	   char species[4]; 		/* String for species name */
	   int 	n_isotopes;		/* # of isotopes for species */
	   int	isotope[5];		/* mass of the isotopes */
	   double abundance[5];		/* and thier abundances in % */
	   };

double select_dcnv(data T[],results Tr[],int n_t_masses,int n_te)
{
int i, j, k;
int	row[N_MASSES], 			/* Index of masses in T[] */
	n_rows, n_cols,
	selected=FALSE;
double	a[N_MASSES][N_SPECIES],		/* Isotopic abundance array */
	b[N_SPECIES][N_COLS],		/* Same as for the REE */
	B[N_SPECIES],			/* Same as for the REE */
	I[N_SPECIES], I_err[N_SPECIES]; /* The answers */
double	dummy, chi_sqr,
	sum_ab, sum_aI;
char	Name[N_SPECIES][4];
static int Mass[N_MASSES] = { 40, 42, 44, 45, 46, 47, 48 };

static struct col compnt[N_SPECIES] = {
	{ "MgO", 2, { 40, 42,  0,  0,  0 }, 
	{ 78.990,11.010, 0.000, 0.000, 0.000 } },
	{ "Ca" , 5, { 40, 42, 44, 46, 48 },
	{ 96.941, 0.647, 2.086, 0.004, 0.187 } },
	{ "SiO", 3, { 44, 45, 46,  0,  0 },
	{ 92.230, 4.670, 3.100, 0.000, 0.000 } },
	{ "Ti" , 3, { 46, 47, 48,  0,  0 },
	{  8.000, 7.300,73.800, 0.000, 0.000 } },
	{ "Sc" , 1, { 45,  0,  0,  0,  0 },
	{  100.0, 0.000, 0.000, 0.000, 0.000 } } };

n_rows = 0;
for(i=0;i<n_t_masses;i++)		/* How many rows can we get */
	{ 				/* from the data, */
	for(j=0;j<N_MASSES;j++)		/* and where are they? */
		{ 	
		if(Mass[j] == (int)T[i].mass) 
			{ row[n_rows] = i; n_rows++; } 
		}
	}

for(i=0;i<N_MASSES;i++)			/* Zero the array */
	for(j=0;j<N_SPECIES;j++) { a[i][j] = (double)0.0; }
	
n_cols = 0;
for(i=0;i<N_SPECIES;i++)		/* Fill in the matrix with */
	{				/* the abundances. */
	for(j=0;j<compnt[i].n_isotopes;j++)
		{
		for(k=0;k<n_rows;k++)
			{
			if(compnt[i].isotope[j] == (int)T[row[k]].mass)
				{
				a[k][n_cols] = compnt[i].abundance[j]/100;
				selected = TRUE;
				}
			}
		}
	if(selected)			/* Fill in the species names. */
		{ strcpy(Name[n_cols],compnt[i].species); n_cols++; }
	selected = FALSE;
	}

/*
 *	Only if the full complement of data is present do
 *	we do the deconvolution, otherwise spurious results
 *	will be forthcomming.		A.J.F., 1987
 */
if(n_rows == N_MASSES && n_cols == N_SPECIES)
	{
	for(i=0;i<n_cols;i++)		/* Form the b[][] matrix */
		{			/* (see the REE notes.) */
		for(j=0;j<n_cols;j++)
			{
			b[i][j] = (double)0.0;
			for(k=0;k<n_rows;k++)
				b[i][j] += a[k][i]*a[k][j]/sq(T[row[k]].sigma);
			}
		}

	if(matinv(n_cols,b) == 0.0) { return((double)ENOINV); }	/* Invert it.*/

	for(j=0;j<n_cols;j++)		/* Form B[] vector (again, */
		{			/* see the REE notes.) */
		B[j] = (double)0.0;
		for(k=0;k<n_rows;k++)
			B[j] += T[row[k]].C*a[k][j]/sq(T[row[k]].sigma);
		}

	for(j=0;j<n_cols;j++)		/* Compute the intensities */
		{			/* and their errors. */
		I[j] = (double)0.0;
		for(k=0;k<n_cols;k++)
			I[j] += b[k][j]*B[k];
		dummy = (double)0.0;
		for(i=0;i<n_rows;i++)
			{
			sum_ab = (double)0.0;
			for(k=0;k<n_cols;k++) sum_ab += b[k][j]*a[i][k];
			dummy += sq(sum_ab)/sq(T[row[i]].sigma);
			}
		I_err[j] = sqrt(dummy);
		}

	chi_sqr = (double)0.0;
	for(i=0;i<n_rows;i++)		/* Compute the Chi squared */
		{			/* just for posterity. */
		sum_aI = (double)0.0;
		for(j=0;j<n_cols;j++) sum_aI += a[i][j]*I[j];
		chi_sqr += sq((T[row[i]].C - sum_aI)/T[row[i]].sigma);
		}
	chi_sqr /= (n_rows-n_cols);	/* Reduced Chi squared. */
	}
else
	{ return((double)ENOMASSES); }		/* Don't do anything. */

for(i=0;i<n_te;i++)			/* Now replace the values in */
	{				/* the Tr[] structure with the */
	for(j=0;j<n_cols;j++)		/* newly computed values. */
		{
		if(strcmp(Tr[i].name,Name[j])==0)
			{ 
			Tr[i].counts = I[j];
			Tr[i].error = I_err[j];
			}
		}
	}
return(chi_sqr);
}
