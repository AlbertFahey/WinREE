/*
 *	int getdata(fp,Data,date,sample)  read in the "unknown"
 *		data file.  It is a simple function and needs 
 *		no explaination.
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

int GetppmData(FILE *fp,ppmData Data[],char *date,char *sample)
{
int i, flag, line=1;
double	a, s;
char	nm[4],
	err_buf[BUFSIZ];

getline(fp,date);
getline(fp,sample);
i=0;
while((flag=fscanf(fp,"%s %lf %lf",nm,&a,&s))!=EOF)
	{ 
	if(flag==NULL)
		{ 
		sprintf(err_buf,"GetppmData: data read error, line %d\n",line);
		AfxMessageBox(err_buf,MB_OK,0);
		return(-1);
		} 
	else 
		{ 
		line++;
		strcpy(Data[i].species,nm);
		Data[i].abund = (float)a;
		Data[i].error = (float)s;
		i++;
		}
	}
return(i);
}
