/*
 *	REE_ABUND	REE abundance computation.
 *
 *	main program for the determination of REE concentrations.
 *	This program calls three functions:
 *		getdata		-to read the data (file or stdin)
 *		dcnv_trace	-figures out which masses to use for 
 *				 what species (for the trace elements.)
 *		conc_ree	-converts the count rate of a species
 *				 into ppm wt.
 *	The prime directive of this program is to read and interpret 
 *	the data in a sensible way.  This is not always easy.
 *
 *	The program was designed to take input from "ree_anal"
 *	(not in the `verbose' (-v) mode.)  A typical usage is:
 *
 *			ree_anal data_file | ree_abund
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

int CreateStandard = FALSE;

//int AbunMain(char *InFile, char *OutFile, char *RefName, char *MinType, float *RefAbun)
int AbunMain(CWinreeDoc *pDoc)
{        
int	n_ree, n_te;
double	ref_counts, n_elements;
char	err_buf[BUFSIZ];
data	T[N_TRE];
results	Tr[N_TRE], R[30];
header	info;
FILE	*fp;

if((fp=fopen(pDoc->m_CountsFile,"r"))==0)		// Check for errors
	{
	sprintf(err_buf,"Cannot open file \"%s\".\n",pDoc->m_CountsFile);
	AfxMessageBox(err_buf,MB_OK,0);
	return(ABUN_ERROR);
	}

info = GetCntsData(fp,R,T,&n_ree,&n_te); // Read the data into T[] and R[].
fclose(fp);

sprintf(pDoc->m_Reference,"%s",info.ref_name);
sprintf(pDoc->m_MineralType,"%s",info.type);
pDoc->m_ppmRefAbund = (float)info.ref_abund;
/*
 *	The rest of the work is done in these functions
 */
ref_counts = dcnv_trace(T,Tr,info,&n_te);
n_elements = conc_ree(R,Tr,info,n_ree,n_te,ref_counts,pDoc->m_ppmFile);

if(n_elements >= (double)(N_TRE+N_REE))
	{ 
	sprintf(err_buf,"WARNING: %.0lf is too many elements!\n",n_elements);
	AfxMessageBox(err_buf,MB_OK,0);
	return(ABUN_ERROR);
	}
return((int)n_elements);
}

