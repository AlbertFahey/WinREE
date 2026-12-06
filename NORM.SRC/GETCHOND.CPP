/*
 *
 *	getchond(fp,CI)		read in the standard abundances
 *		from the file pointed to by `fp'.  It's name
 *		and the structure `CI' are as they are for
 *		purely historical reasons.
 *		(i.e. CI abundances = Chondritic abundances)
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	AUTHOR:
 *		Albert J. Fahey		Sept. 1987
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
#include "../Norm.src/NormDefs.h"

int getchond(FILE *fp, standard CI[])
{
int i, flag, line=1;      
char	err_buf[BUFSIZ];
float	a;
char	nm[4];

i=0;
while((flag=fscanf(fp,"%s %f",nm,&a))!=EOF)
	{ 
	if(flag==NULL)
		{ 
		sprintf(err_buf,"getchond: data read error, line %d\n",line);
		AfxMessageBox(err_buf,MB_OK,0);
		return(FILE_ERROR);		
		} 
	else 
		{ 
		line++;
		strcpy(CI[i].name,nm);
		CI[i].ppm = a;
		i++;
		}
	}
return(i);
}
