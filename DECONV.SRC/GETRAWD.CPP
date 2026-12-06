/*
 *	SYNOPSIS:
 *		header getdata(fp,R,T,I,a,n_r_masses,n_t_masses)
 *		FILE *fp;
 *		int *n_r_masses, *n_t_masses;
 *		data R[], T[]; 
 *		results I[];
 *		double a[][N_COLS];
 *
 *	GETDATA reads the data from an arbitrary REE data file
 *	that is in the NEW (as of Sept. 1987) format.  It fills
 *	up two arrays of structures called `data' in R[], and T[].
 *	It also decides what matrix is needed to deconvolve the
 *	measured count rates into the intensities of the respective
 *	elements.
 *	In addition, it provides some other information for the
 *	rest of the program and other programs by returning the 
 *	`header' structure called `info'.
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	AUTHOR:
 *		Albert J. Fahey		Sept. 1987
 */
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <afxwin.h>			// MFC core and standard components
#include <afxext.h> 		// MFC extensions (including VB)
#include "../winree/resource.h"
#include "../winree/AnalysisDialog.h"
#include "../winree/DiagnosticDialog.h"
#include "../winree/winredoc.h"
#include "../Deconv.src/DcnvDefs.h"
#include "../Ree_Abun.src/AbunDefs.h"

header GetRawData(FILE *fp,data R[], data T[],results I[], double a[][N_COLS],int *n_r_masses,int *n_t_masses)
{
int i, j, k, flag;
extern	int verbose;
char	errbuf[BUFSIZ];
int	col, selected, n_isotopes, m, line=0;
char	buf[BUFSIZ], symbol[4], file[MAXNAMLEN], s[15];
double	mass, tm, counts, error, bg_CR, abundance, test_abund;
header	info;
FILE	*mfp;

info.ErrorFlag = FILE_OK; 


for(i=0;i<N_COM_LINES;i++)	/* Comment lines. */
	{ 
	getline(fp,buf); 
	line++;
	if(stricmp(buf,"Out") == 0)
		{ i--; }
	switch(i+1)
		{
		case 0:
			break;
		case 1:
			if(strlen(buf) < MAX_1)
				{ strcpy(info.date,buf); }
			else
				{ 
				data_err("getdata",line);
				info.ErrorFlag = FILE_ERROR;
				return(info); 
                                }
			break;
		case 2:
			if(strlen(buf) < MAX_2)
				{ strcpy(info.sample,buf); }
			else
				{ 
				data_err("getdata",line);
				info.ErrorFlag = FILE_ERROR;
				return(info); 
				}
			break;
		case 3:
			if(strlen(buf) < MAX_1)
				{ strcpy(info.ref,buf); }
			else
				{ 
				data_err("getdata",line);
				info.ErrorFlag = FILE_ERROR;
				return(info); 
                                }
			break;
		case 4:
			if(strlen(buf) < MAX_1)
				{ strcpy(info.type,buf); }
			else
				{ 
				data_err("getdata",line);  				
				info.ErrorFlag = FILE_ERROR;
				return(info); 
				}
			break;            
		case 7:
			if(sscanf(buf,"%s %s %lf",s,s,&info.ref_abund) <= 0)
				{ data_err("getdata",line); exit(-1); }
			if(info.ref_abund > 100)
				{
				data_err("getdata",line);
				sprintf(errbuf,
					"getdata: The \"%s\" abundance is %.2g%. It should be <= 100%\n",
					info.ref,info.ref_abund);
				AfxMessageBox(errbuf,MB_OK,0);
				info.ErrorFlag = FILE_ERROR;
				return (info);
				}
			break;
		}
	}
line ++;
if(fscanf(fp,"%s %s %lf",buf,buf,&bg_CR) <= 0)
	{
	data_err("getdata",line);
	info.ErrorFlag = FILE_ERROR;
	return(info); 
	}
if(bg_CR > 1.0)
	{
	sprintf(errbuf,
		"getdata: WARNING: High background at %.2g cts/sec",
		bg_CR);
	AfxMessageBox(errbuf,MB_OK,0);
	}
else if(bg_CR < 0.0)
	{
	sprintf(errbuf,
		"getdata: WARNING: Negative background at %.2g cts/sec, setting to 0",
		bg_CR);
	AfxMessageBox(errbuf,MB_OK,0);
	bg_CR = 0.0;	
	}
	
i=0; j=0;
while((flag=fscanf(fp,"%lf %lf %lf %lf",&mass,&tm,&counts,&error))!=EOF)
	{ 
	line ++;
	if(flag==0)
		{ 
		data_err("getdata",line);
		info.ErrorFlag = FILE_ERROR;
		return(info);
		}
	if(tm > 0.0 && counts > 0.0)
		{
		if(mass>=FIRST_REE_MASS && mass<=LAST_REE_MASS)
			{
			if((R[j].sigma = error/tm)<=0.0) /* Errors */
				{ R[j].sigma = 1.0; }
			R[j].C = counts/tm - bg_CR;	/* Convert to Rates */
			R[j].mass = mass;
			j++;
			}
		else
			{
			if((T[i].sigma = error/tm)<=0.0) /* Errors */
				{ T[j].sigma = 1.0; }
			T[i].C = counts/tm - bg_CR;	/* Convert to Rates */
			T[i].mass = mass;
			i++;
			}
		}
	}
*n_t_masses = i;
*n_r_masses = j;

sprintf(file,"%s",MATRIX);
if((mfp = fopen(file,"r")) == 0)	/* Open the matrix file. */
	{
	sprintf(errbuf,"\ngetdata: cannot open file \"%s\"\n",file);
	AfxMessageBox(errbuf,MB_OK,0);
	info.ErrorFlag = FILE_ERROR;
	return(info);
	}

for(i=0;i<N_COLS;i++)		/* Zero the matrix. */
	for(j=0;j<N_ROWS;j++) a[j][i] = (double)0.0;

col = 0; selected = FALSE; line = 0;
while(flag=(fscanf(mfp,"%s %d",symbol,&n_isotopes)) != EOF) 
	{			/* Scan the matrix file for */
	line ++;		/* measured masses and species. */
	if(flag == 0)		/* Check for errors. */
		{
		data_err("getdata",line);
		sprintf(errbuf,"getdata: file = \"%s\"\n",file);
		AfxMessageBox(errbuf,MB_OK,0);
		info.ErrorFlag = FILE_ERROR;
		return(info);
		}
	for(j=0;j<n_isotopes;j++)
		{
		flag = fscanf(mfp," %d-%lf ",&m,&abundance);
		line ++;
		if(flag <= 0)	/* Check for errors. */
			{
			data_err("getdata",line);
			sprintf(errbuf,"getdata: file = \"%s\"\n",file);
			AfxMessageBox(errbuf,MB_OK,0);
			info.ErrorFlag = FILE_ERROR;
			return(info);
			}
		for(k=0;k<*n_r_masses;k++)
			{
			if(m == (int)R[k].mass)
				{
				a[k][col] = abundance/100;
				selected = TRUE;
				}
			}
		}
	if(selected)
		{ 
		test_abund = (double)0.0;
		for(k=0;k<*n_r_masses;k++)
			{ test_abund += a[k][col]; }
		if(test_abund > ABUND_CUTOFF)
			{ strcpy(I[col].name,symbol); col++; }
		else	{ for(k=0;k<*n_r_masses;k++)
				a[k][col] = (double)0.0; }
		}                                         
	if(col >= N_COLS)
		{       
		sprintf(errbuf,"getdata: Too many columns in matrix!");
		AfxMessageBox(errbuf,MB_OK,0);
		info.ErrorFlag = FILE_ERROR;
		return(info);
		}	
	selected = FALSE;
	}
fclose(mfp);
strcpy(I[col].name,"F");	// A Place for the oxide factor
info.columns = col;
return(info);
}

/*
 *	Function to report data Read Errors
 */
void data_err(char *func,int line)
{
char buf[BUFSIZ];
sprintf(buf,"\n%s: raw data file read error! line: %d\n",func,line);
AfxMessageBox(buf,MB_OK,0);
return;
}

