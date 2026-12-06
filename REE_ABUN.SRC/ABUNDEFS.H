/*
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	AUTHOR	Albert J. Fahey		 October, 1987
 *		WASHINGTON UNIVERSITY	ION PROBE GROUP
 *
 */
#define N_TRE		50
#define N_SPECIES	5
#define N_MASSES	7

#define FILE_OK		1
#define FILE_ERROR	(-4)

#define ABUN_OK		1
#define ENOINV		(-1)		// Error, no inverse
#define ENOMASSES	(-2)		// Error, not enough masses
#define ABUN_ERROR	(-3)
#define ERR_MATSIZE	(-5)
#define ERR_MATSING	(-6) 

#define SF_DIR		"C:\\DATA\\REE_pro"
#define TE_DIR		"C:\\DATA\\REE_pro"
#define TE_FILE		"STE_abun"

// Function Prototypes
//int	AbunMain(char *InFile, char *OutFile, char *RefName, char *Type, float *RefAbund);
int	AbunMain(CWinreeDoc *pDoc);
int	conc_ree(results R[], results Tr[], header info,
		int n_ree, int n_te, double ref_counts, char *OutFile);
double	dcnv_trace(data T[],results Tr[],header info,int *n_te);
header	GetCntsData(FILE *fp,results R[],data T[],int *n_ree,int *n_te);
int	instring(char *test,char *string); 
double	select_dcnv(data T[],results Tr[],int n_t_masses,int n_te);
		