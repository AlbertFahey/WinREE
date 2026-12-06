/*
 *	getdata		read the input data into two structures.
 *
 *		Actually three structures in total are involved.
 *		Two arrays of structures, one called R[] holds
 *		the REE data (see "./defs.h"), the other, T[], holds 
 *		the "trace" element data (also see "./defs.h".)
 *
 *		A structure of type header is returned by this function.
 *		This structure contains information needed by other
 *		parts of the program but is more or less unrelated
 *		to other members of the structure.
 *
 * 	WARNING: According to "Kernighan and Ritchie", functions
 *		cannot return structures or have structures passes
 *		as arguements to them, however, I think that all
 *		respectable C compilers must allow this by now.
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	AUTHOR: Albert J. Fahey		Oct, 1987
 */
#include <stdio.h>
#include <ctype.h> 
#include <afxwin.h>			// MFC core and standard components
#include <afxext.h> 		// MFC extensions (including VB)
#include "../winree/resource.h"
#include "../winree/AnalysisDialog.h"
#include "../winree/DiagnosticDialog.h"
#include "../winree/winredoc.h"
#include "../Deconv.src/DcnvDefs.h"
#include "../Ree_Abun.src/AbunDefs.h"

header GetCntsData(FILE *fp,results R[],data T[],int *n_ree,int *n_te)
{
int i, j;
char	buf[100], dummy[30];
header	info;

fscanf(fp,"%s %s",dummy,info.file_name);
fscanf(fp,"%s %s",dummy,info.type);
fscanf(fp,"%lf %s %s",&info.ref_abund,dummy,info.ref_name);
getc(fp);		/* For DOS Only */
getline(fp,info.date);			/* The 4th line is the data. */
getline(fp,info.sample);		/* The 6th line is the sample name. */

i=0; j=0;
while(getline(fp,buf)!=EOF)
	{
	if(isdigit(buf[0])) 	/* These are the "trace" elements. */
//		&& (isdigit(buf[1]) || isspace(buf[1])))
		{
		sscanf(buf,"%lf %lf %lf",&T[i].mass,&T[i].C,&T[i].sigma);
		i++;
		}
	else if(isupper(buf[0]) /* These are the REE and REE oxides */
		&& islower(buf[1])
		&& (isspace(buf[2]) || buf[2] == 'O'))
		{
		sscanf(buf,"%s %lf %lf",R[j].name,&R[j].counts,&R[j].error);
		j++;
		}
	else			/* This is trailing junk. */
		{
		if(instring("Reduced",buf) > 0)
			{ sscanf(buf,"%s %s %s %s %lf",
				dummy,dummy,dummy,dummy,&info.chi_sqr); }
		if(instring("Oxide",buf) > 0)
			{ sscanf(buf,"%s %s %s %lf",
				dummy,dummy,dummy,&info.F); }
		}
	}
*n_ree = j;
*n_te = i;
return(info);
}
