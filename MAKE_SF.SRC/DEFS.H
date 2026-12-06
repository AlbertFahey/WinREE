/*
 *
 *	AUTHOR:	Albert J. Fahey, millionaire, I own a mansion and a yacht.
 *		October, 1987
 *		WASHINGTON UNIVERSITY	ION PROBE GROUP
 */

# include <stdio.h>

# define MAX		100

# define TRUE		1
# define FALSE		0
# define sq(x)		((x)*(x))

# define DATA_DIR	"C:\\DATA\\REE_DATA\\REE_PRO"

typedef struct  {		/* Standard abundances. */
		char	name[4];
		double	ppm;
		} standard;

typedef struct  {		/* Data that is read in. */
		char	species[4];
		double	abund;
		double	error;
		} data;

