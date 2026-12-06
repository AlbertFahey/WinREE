# include <stdio.h>
# include <math.h>

main(argc,argv)
char *argc;
int argv[];
{
register i, j;
float	M[MAXMASSES],		/* The mass */
	T[MAXMASSES],		/* The Count Time per Cycle */
	C[MAXMASSES],		/* The Average Counts per Cycle */
	Sigma[MAXMASSES];	/* The Error */
float	SumT, SumC, SumSigma2,
	AllMasses[MAXMASSES];
int	n_files, N[MAXMASSES];
char	*filename[MAXFILES];
char	Date[30],
	Sample[128],
	RefOxide[30],
	MineralType[128];

