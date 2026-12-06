/*	matinv.c - matrix inversion
 *
 *	SYNOPSIS:
 *		double	matinv(n,ary)
 *		int	n;
 *		double	ary[][N_COLS];
 *
 *	DESCRIPTION:
 *		Inverts an nxn matrix of doubles in place.
 *		The return value is the determinant of the origional matrix.
 *		The algorithm is from Bevington.
 *
 *	DIAGNOSTICS:
 *		A zero value  of the determinant implies a singular
 *		matrix and no inverse takes place.
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	AUTHOR:
 *		M Jones		JUL 83		COSMIC RAY GROUP, WU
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

double matinv(int n,double ary[][N_COLS])
{
extern	int verbose; 
char	errbuf[BUFSIZ];
double	det, amax, tmp, dummy;
int i, j, k;
static	int ik[N_COLS], jk[N_COLS];

if(n>N_COLS) 
	{
	sprintf(errbuf,
		"matinv: matrix too large, n=%d > %d (MAX)\n",
		n,N_COLS); 
	AfxMessageBox(errbuf,MB_OK,0);
	return(0.0);
	}
det = (double)1.0;
for(k=0;k<n;k++)	/* find the largest arg[i][j] in rest of matrix  */
	{
 	amax = (double)0.0;
	for(i=k;i<n;i++)
		{
		for(j=k;j<n;j++)
			{
			if(fabs(ary[i][j])>=fabs(amax))
				{
				amax=ary[i][j];
				ik[k] = i;
				jk[k] = j;
				}
			}
		}
	if(amax==0.0) 
		{
		for(i=0;i<n;i++) 
			{ 
			dummy = 0.0;
			for(j=0;j<n;j++) dummy += fabs(ary[i][j]);
			if(dummy == 0.0)
				{
				sprintf(errbuf,
					"Aborting! Row %d is all zeros!",
					i);
				AfxMessageBox(errbuf,MB_OK,0);
				return(0.0);
				}
			dummy = 0.0;
			for(j=0;j<n;j++) dummy += fabs(ary[j][i]);
			if(dummy == 0.0)
				{
				sprintf(errbuf,
					"Aborting! Column %d is all zeros!",
					i);
				AfxMessageBox(errbuf,MB_OK,0);
				return(0.0);
				}
			}
		return(0.0);
		}
	/* interchange rows and cols to put amax in arg[k][k] */
	i=ik[k];
	if(i>k)
		for(j=0;j<n;j++)
			{
			tmp = ary[k][j];
			ary[k][j] = ary[i][j];
			ary[i][j] = (double)(-1.0)*tmp;
			}
	j = jk[k];
	if(j>k)
		for(i=0;i<n;i++)
			{
			tmp = ary[i][k];
			ary[i][k] = ary[i][j];
			ary[i][j] = (double)(-1.0)*tmp;
			}
	/* accumulate elements of inverse matrix */
	for(i=0;i<n;i++)
		if(i!=k)ary[i][k] /= (double)(-1.0)*amax;
	for(i=0;i<n;i++)
		for(j=0;j<n;j++)
			if(i!=k && j!=k) ary[i][j]+=ary[i][k]*ary[k][j];
	for(j=0;j<n;j++)
		if(j!=k) ary[k][j] /= amax;
	ary[k][k] = (double)1.0/amax;
	det *= amax;
	}

for(k=n-1;k>=0;k--)	 /* restore order of matrix */
	{
	j=ik[k];
	if(j>k)
		for(i=0;i<n;i++)
			{
			tmp = ary[i][k];
			ary[i][k] = (double)(-1.0)*ary[i][j];
			ary[i][j] = tmp;
			}
	i=jk[k];
	if(i>k)
		for(j=0;j<n;j++)
			{
			tmp = ary[k][j];
			ary[k][j] = (double)(-1.0)*ary[i][j];
			ary[i][j] = tmp;
			}
	}
// if(det == 0.0) det = 1;		// I don't remember this!?!
return(det);
}
