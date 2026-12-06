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
# include "defs.h"
# include <math.h>

int getdata(fp,Data,date,sample)
FILE *fp;
data Data[];
char *date, *sample;
{
register i, flag, line=1;
extern	int verbose;
double	a, s;
char	nm[4];

if(verbose) { printf("Reading data now ... "); }
getline(fp,date);
getline(fp,sample);
i=0;
while((flag=fscanf(fp,"%s %lf %lf",nm,&a,&s))!=EOF)
	{ 
	if(flag==NULL)
		{ 
		fprintf(stderr,"getdata: data read error, line %d\n",line);
		exit(-1);
		} 
	else 
		{ 
		line++;
		strcpy(Data[i].species,nm);
		Data[i].abund = a;
		Data[i].error = s;
		i++;
		}
	}
if(verbose) { printf("Done.\n"); }
return (i);
}
