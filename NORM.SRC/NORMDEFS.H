/*
 *	Header file for CI normalization program.
 *
 *	AUTHOR:	Albert J. Fahey, millionaire, I own a mansion and a yacht.
 *		October, 1987
 *		WASHINGTON UNIVERSITY	ION PROBE GROUP
 */

#define MAX		100
#define sq(x)		((x)*(x))
#define DATA_DIR	"C:\\DATA\\REE_PRO"
#define NORM_OK		1
#define NORM_ERROR	(-1)

typedef struct  {		/* CI abundances. */
		char	name[4];
		float	ppm;
		} standard;

typedef struct  {		/* Data that is read in. */
		char	species[4];
		float	abund;
		float	error;  
		} ppmData;     

//int	NormMain(char *ppmFile, char *NormFile, char *std_file);
int	NormMain(CWinreeDoc *pDoc);
int	getchond(FILE *fp, standard CI[]);
int	GetppmData(FILE *fp,ppmData Data[],char *date,char *sample);


