/* 
 *	make_sf [-f std_file] [file]
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	By Albert J. Fahey		Oct. 1993
 *					CALTECH ION PROBE GROUP
 */
# include "defs.h"
# include <math.h>

int	verbose = FALSE;

main(argc,argv)
int argc;
char *argv[];
{
register i, j;
extern int verbose;
int	nfiles=0;
int	n_elements, n_standards,
	getdata(), getchond();
char	*file, date[80], sample[200],
	command[40],
	*std_file="NO FILE SPECIFIED",
	*getenv();
data	Data[MAX];
standard Reference[MAX];
FILE	*fp, *fopen();

for(i=1;i<argc;i++)		/* get the command line arguments */
	{
	if(argv[i][0]=='-')	/* The options */
		{
		switch(argv[i][1])
			{
			case 'v':	/* Verbose mode */
				verbose = TRUE;
				break;
			case 'f':	/* Standards file. */
				i++;
				std_file = argv[i];
				break;
			default:
				Usage(command);
			}
		}
	else				/* The filename */
		{
		if(access(argv[i],0)==NULL && access(argv[i],4)==NULL)
			{ file = argv[i]; nfiles++; }
		else	{ fprintf(stderr,"%s: cannot access file \"%s\".\n",
				command,argv[i]); exit(-1); }
		}
	}

if(nfiles == 0) 
	{ fp = stdin; }
else if((fp=fopen(file,"r"))==NULL)
	{
	fprintf(stderr,"%s: Cannot open file \"%s\"\n",command,file);
	exit(-1);
	}

n_elements = getdata(fp,Data,date,sample);

if(fp != stdin) { fclose(fp); }

if(verbose) { printf("Standards file: %s\n",std_file); }

if(access(std_file,0)!=NULL || access(std_file,4)!=NULL)
	{
	fprintf(stderr,
		"%s: Cannot access standards file \"%s\"\n",
		command,std_file);
	exit(-1);
	}
else
	{ fp=fopen(std_file,"r"); }

n_standards = getStdFile(fp,Reference);
fclose(fp);

for(i=0;i<n_elements;i++)
	{
	for(j=0;j<n_standards;j++)
		{
		if(strcmp(Reference[j].name,Data[i].species) == 0)
			{
			printf("%-3s\t%10.3f\n",
				Data[i].species,
				Reference[j].ppm/Data[i].abund);
			}
		}
	}
}

Usage(name)
char *name;
{ fprintf(stderr, "Usage: %s [-v] [-f std_file] [file]\n",name); exit(0); }
