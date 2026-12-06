/*
 *
 *	getStFile(fp,R)	read in the standard abundances
 *		from the file pointed to by `fp'.
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	AUTHOR:
 *		Albert J. Fahey		Sept. 1987	WU
 *							April 1993	CIT
 */
# include "defs.h"
# include <math.h>

int getStdFile(fp,R)
FILE	*fp;
standard R[];
{
register i, flag, line=1;
extern	int verbose;
double	a;
char	nm[4];

if(verbose) { printf("Reading standard abundances now ... "); }

i=0;
while((flag=fscanf(fp,"%s %lf",nm,&a))!=EOF)
	{ 
	if(flag==NULL)
		{ 
		fprintf(stderr,"getStFile: data read error, line %d\n",line);
		exit(-1);
		} 
	else 
		{ 
		line++;
		strcpy(R[i].name,nm);
		R[i].ppm = a;
		i++;
		}
	}
if(verbose) { printf("Done.\n"); }
return (i);
}
