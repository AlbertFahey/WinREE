/*
 *	Header file for REE analysis programs.
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	AUTHOR:	Albert J. Fahey, millionaire, I own a mansion and a yacht.
 *		October, 1987
 *		WASHINGTON UNIVERSITY	ION PROBE GROUP
 */                                         

#define FIRST_REE_MASS	133		/* Default first REE mass */
#define LAST_REE_MASS	180		/* Default last REE mass */
#define N_REE		17		/* The number of REE */
#define N_REE_O		9		/* The number of REE Oxides */
#define N_COLS		27		/* Number of Columns in a[][] matrix */
#define N_ROWS		48		/* Number of Rows in a[][] matrix */
#define ABUND_CUTOFF	0.099
#define MAXNAMLEN	256

#define P2_LOMASS	155		/* Definitions for the second */
#define P2_HIMASS	169		/* iteration. */
#define La_OER		0.282		/* Oxide to element ratios */
#define Ce_OER		0.320
#define Pr_OER		0.239
#define Nd_OER		0.189
#define Sm_OER		0.078
#define Eu_OER		0.050

#define P3_LOMASS	170		/* Definitions for the third */
#define P3_HIMASS	180		/* iteration. */
#define Gd_OER		0.163		/* Oxide to element ratios */
#define Tb_OER		0.140

#define N_COM_LINES	11		/* Number of comment lines in file */
#define TRUE		1
#define FALSE		0                   

#define FILE_OK		1
#define FILE_ERROR	(-4)

#define COUNTS_OK	1
#define COUNTS_ERROR	(-3)

#define DCNV_ERROR	(-1.0)

#define sq(x)		((x)*(x))

#define MATRIX		"C:\\DATA\\REE_pro\\iso_REE"
#define OXIDES		"C:\\DATA\\REE_pro"

typedef struct  {		/* Raw data. */
		double	C;
		double	sigma;
		double	mass;
		} data;

typedef struct  {		/* Computed species intensities. */
		double	counts;
		double	error;
		char	name[4];
		} results;

#define MAX_1	100
#define MAX_2	100                                          

typedef struct  {		// Other needed information.
		char	file_name[MAXNAMLEN];
		char	ref_name[15];
		char	date[MAX_1];
		char	sample[MAX_2];
		char	ref[MAX_1];
		char	type[MAX_1];
		double	ref_abund;   
		double	chi_sqr;
		double	F;
		int	columns;
		int	ErrorFlag;
		} header;

typedef struct	{		// Oxide to element ratios.
		double	La;
		double	Ce;
		double	Pr;
		double	Nd;
		double	Sm;
		double	Eu;
		double	Gd;
		double	Tb; 
		int	ErrorFlag;
		} oxide;

//	Function Prototypes ...
double	dcnv_1(int n_rows, int n_cols, data R[], double a[][N_COLS], results I[], oxide O);
double	dcnv_2(int n_rows, int n_cols, data R[], double a[][N_COLS], results I[], oxide O);
double	dcnv_3(int n_rows, int n_cols, data R[], double a[][N_COLS], results I[], oxide O);	       
int		DcnvMain(CWinreeDoc *pDoc);
//int	DcnvMain(char *infile, char *outfile, float *chi, float *F);
header	GetRawData(FILE *fp, data R[], data T[], results I[], double a[][N_COLS], int *n_r_masses,int *n_t_masses);
int		getline(FILE *fp, char *s);
oxide	getoxides(char *type);
double	matinv(int n,double ary[][N_COLS]); 
void	data_err(char *func,int line);




