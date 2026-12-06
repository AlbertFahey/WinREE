# include <stdio.h>
# include <math.h>

main(argc,argv)
int argc;
char *argv[];
{
register i;
char	name[BUFSIZ],
	*filename;
float	OldNumber, Factor;
FILE *fp, *fopen();

for(i=1;i<argc;i++)
	{
	if(argv[i][0] == '-')
		{
		switch(argv[i][1])
			{
			case 'f':
				i++;
				Factor = atof(argv[i]);
				break;
			default:
				usage(argv[0]);
				exit(0);
			}
		}
	else
		{
		if(access(argv[i],04) != 0)
			{
			fprintf(stderr,"Cannot access file %s\n",argv[i]);
			exit(0);
			}
		else
			{ filename = argv[i]; }
		}
	}

if((fp = fopen(filename,"r")) == NULL)
	{
	fprintf(stderr,"Cannot open file %s\n",filename);
	exit(0);
	}

while(fscanf(fp,"%s %f",name,&OldNumber) != EOF)
	{ printf("%s\t%.4f\n",name,Factor*OldNumber); }
}

usage(name)
char *name;
{
fprintf(stderr,"Usage: %s -f (Factor) filename\n",name);
}
