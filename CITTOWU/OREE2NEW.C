/*
 *      oree2new        This program reads data files from
 *              the Old Caltech format (a la Allen Kennedy)
 *              and converts them into a format that my programs
 *              from St. Louis can understand.
 *
 *              Since Allen Kennedy's data files are only ratios
 *              to Ca I assume that Ca has 10^6 counts at mass 43
 *              and the total counting time was 1 second per cycle.
 *
 *      AUTHOR: Albert J. Fahey                 CIT Ion Probe Group
 *              April, 1993
 */
# include <stdio.h>
# include <math.h>
# include <fcntl.h>
# include <io.h>

# define TRUE           1
# define FALSE          0

int     verbose = FALSE;

# define MAX            40
# define sq(x)          ((x)*(x))

# define N_DUMMY_LINES  2

main(argc,argv)
int argc;
char *argv[];
{
register i, j;
double  Ratio[MAX], RatioError[MAX];
double  Count[MAX], Error[MAX];
double	Dummy;
float   RefConc = 10.0,
	PrimCurrent = 5.0,
	BkgdCountRate = 0.0;
float   C_Ca=1000000.0, T_Ca, E_Ca=0.0, R_Ca, Rate;
int     M_Ca;
char    *filename="NO FILE SPECIFIED";
FILE    *fp, *fopen();
char    *sample = "Unknown Sample";
char    *reference = "CaO";
char    *mineral = "Oxide";
char    TimeStamp[BUFSIZ];
int     blocks, cycles, V_Offset=(-80), dummy,
	Day, Month, Year=93;
void    usage();
static int mass[] =    {   30, 133, 138, 139, 140, 141, 146, 147, 151, 157,
		          159, 160, 161, 163, 165, 166, 167, 168, 169, 170,
		          172, 174, 175, 178, 180,  19,  45,  47,  51,  54,
			   69,  74,  88,  89,  93,  94, 248, 254 };
static double Time[] = {  1.0,10.0,10.0,10.0,10.0,10.0,10.0,10.0,10.0,10.0,
			 10.0,10.0,10.0,10.0,10.0,10.0,10.0,10.0,10.0,10.0,
                         10.0,10.0,10.0,10.0,10.0, 1.0,10.0,10.0,10.0, 2.0,
                         10.0,10.0,10.0,10.0,10.0,10.0,10.0,10.0 };
int     n_masses;

for(i=1;i<argc;i++)
	{
	if(argv[i][0] == '-')
		{
		switch(argv[i][1])
			{
			case 'v':
				verbose = TRUE;
				break;
			case 's':
				i++;
				sample = argv[i];
				break;
			case 'r':
				i++;
				reference = argv[i];
				break;
			case 'm':
				i++;
				mineral = argv[i];
				break;
			case 'c':
				i++;
				RefConc = atof(argv[i]);
				break;
			case 'y':
				i++;
				Year = atoi(argv[i]);
				break;
			case 'p':
				i++;
				PrimCurrent = atof(argv[i]);
				break;
			case 'b':
				i++;
				BkgdCountRate = atof(argv[i]);
				break;
			case 'i':
				i++;
				C_Ca = atof(argv[i]);
				break;
			case 'e':
				i++;
				E_Ca = atof(argv[i]);
				break;
			default:
				usage(argv[0]);
				exit(0);
			}
		}
	else
		{
		if(access(argv[i],O_RDONLY) == 0)
			{ filename = argv[i]; }
		else
			{
			fprintf(stderr,"%s: cannot access file: \"%s\"\n",
				argv[0],argv[i]);
			exit(0);
			}
		}
	}

if((fp = fopen(filename,"r")) == 0)
	{
	fprintf(stderr,"%s: cannot open file: \"%s\"\n",argv[0],filename);
	exit(0);
	}
/*
 *      Read the Data
 */
fscanf(fp,"%s %d %d %d",TimeStamp,&dummy,&blocks,&cycles);
sscanf(TimeStamp,"%d:%d:",&Month,&Day); /* Pull the day and month off */
/*      There are some dummy lines, usually two.        */
for(i=0;i<N_DUMMY_LINES;i++)
	{ fscanf(fp,"%d",&dummy); }
/*      The next line is the number of masses less one  */
fscanf(fp,"%d",&n_masses);
n_masses++;
/*      One more dummy line.    */
fscanf(fp,"%d",&dummy);
/*      Diagnostic printing     */
if(verbose)
	{
	printf("%d masses to be read.\n",n_masses);
	printf("For %d blocks and %d cycles\n",blocks,cycles);
	}
/*      The Data        */
for(i=0;i<n_masses;i++)                 /* Errors first */
	{ fscanf(fp,"%lf",&RatioError[i]); }
for(i=0;i<n_masses;i++)                 /* Then the data */
	{
	fscanf(fp,"%lf",&Ratio[i]);
	Ratio[i] /= 10000;
        }
fclose(fp);
if(verbose)
	{ for(i=0;i<n_masses;i++) { printf(" R = %.3lf\n",Ratio[i]); } }
/*      Now calculate the counts, etc ... */
T_Ca = (float)(2*blocks*cycles);  /* Just defined for Ca */
C_Ca *= T_Ca;
R_Ca = C_Ca/T_Ca;
if(E_Ca == 0.0)
	{ E_Ca = (float)sqrt(C_Ca); }
else
	{ E_Ca /= 1000/(C_Ca/T_Ca); }
M_Ca = 42;
if(verbose) { printf("C_Ca = %g T_Ca = %f  M_Ca = %d\n",C_Ca,T_Ca,M_Ca); }
for(i=0;i<n_masses;i++)
	{
        Time[i] *= blocks*cycles;	/* The total count time */
	Count[i] = Ratio[i]*C_Ca*Time[i]/T_Ca;
	Rate = Count[i]/Time[i];
        /* RatioError[i] /= 2.0/sqrt((double)(blocks*cycles)); */
	RatioError[i] /= 1000.0/Rate;	/* This is sigma on the ratio */
        Error[i] = RatioError[i]*Time[i];
        if(verbose)
		{
		printf("Mass[%d] = %d  Count[%d] = %g  Time[%d] = %g\n",
			i,mass[i],i,Count[i],i,Time[i]);
		}
	}
/*      Now Print out the answer        */
printf("%d-%d-%d\n",Year,Month,Day);
printf("%s\n",sample);
printf("%s\n",reference);
printf("%s\n",mineral);
printf("Time for measurements (hours, minutes, seconds)\n");
printf("%d\t%d\t%d\n",0,0,0);
printf("Ref. Conc. \t%.3f\n",RefConc);
printf("Volt. Offset %.1f\n",V_Offset);
printf("Nr. of Cycles %d\n",blocks*cycles);
printf("Pr. Beam Current %.3f\n",PrimCurrent);
printf("Pr. Beam Cr. Err %.3f\n",0.0);
printf("Bgrd Counts %.5f\n",BkgdCountRate);
/*      Now the data at each mass       */
printf("%-10d %-10.1f %-13.4f %-13.4f\n",M_Ca,T_Ca,C_Ca,E_Ca);
for(i=0;i<n_masses;i++)
	{
	printf("%-10d %-10.1lf %-13.4lf %-13.4lf\n",
	mass[i],Time[i],Count[i],Error[i]);
	}
}

void usage(name)
char *name;
{
fprintf(stderr,
	"Usage: %s [-v][-s Samp][-r Ref][-m Min][-c Conc][-y Yr][-p I][-b C][-i CntRt][-e Error] filename\n",
	name);
fprintf(stderr," The options are as follows:\n");
fprintf(stderr,"\t-v        verbose accounting of processing.\n");
fprintf(stderr,"\t-s Samp   put in the sample name after the \"-s\"\n");
fprintf(stderr,"\t-r Ref    Reference Concentration (e.g. CaO, SiO)\n");
fprintf(stderr,"\t          (NOTE: SiO really means SiO2 ...)\n");
fprintf(stderr,"\t-m Min    Mineral Type (e.g. silicate, oxide, hibonite)\n");
fprintf(stderr,"\t-c Conc   Concentration in Wt. \% of the refernce oxide\n");
fprintf(stderr,"\t-y Yr     The year the data was taken\n");
fprintf(stderr,"\t-p I      The primary beam current\n");
fprintf(stderr,"\t-b C      The Background Count Rate\n");
fprintf(stderr,"\t-i CntRt  The mean intensity of the 42Ca signal (cnts/sec)\n");
fprintf(stderr,"\t-e Error  Error on the 42Ca count rate\n");
fprintf(stderr,"filename    The name of the Original Data File\n");
}
