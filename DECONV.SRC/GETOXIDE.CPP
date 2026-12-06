/*
 *	getoxides	reads standard oxide to element
 *		ratios from a file.
 *
 *		This function fills up a structure of type 
 *		`oxide' with the oxide/element ratios for
 *		a given type of mineral (i.e. oxide, 
 *		hibonite, etc ...).
 *
 *		It has a default setting in case the mineral
 *		is unknown.  The major work of this function
 *		is to decode the data from the oxide/element
 *		ratio file.
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	AUTHOR:	Albert J. Fahey		Oct. 1987
 */
#include <stdio.h>
#include <math.h>
#include <ctype.h>
#include <io.h>   
#include <afxwin.h>			// MFC core and standard components
#include <afxext.h> 		// MFC extensions (including VB)
#include "../winree/resource.h"
#include "../winree/AnalysisDialog.h"
#include "../winree/DiagnosticDialog.h"
#include "../winree/winredoc.h"
#include "../Deconv.src/DcnvDefs.h"
#include "../Ree_Abun.src/AbunDefs.h"

oxide getoxides(char *type)
{
int i, flag, line = 0;
extern	int verbose;
int	Response;
char	errbuf[BUFSIZ];
char	c, file[MAXNAMLEN], name[10];
double	ratio;
oxide	O;
FILE	*fp;

O.ErrorFlag = FILE_OK;

for(i=0;i<(int)strlen(type);i++)		/* Convert to all lower case. */
	{ c = type[i]; if(isupper(c)) type[i] = tolower(c); }

sprintf(file,"%s/%s",OXIDES,type);

if(access(file,04) == (-1))
	{
	sprintf(errbuf,			/* Warn the user of unknown minerals */
		"\"%s\" Unknown mineral type. Assign default oxide ratios?\n",
		type);
	Response = AfxMessageBox(errbuf,MB_YESNO,0);
	if(Response == IDNO)
		{
		O.ErrorFlag = FILE_ERROR;
		return(O);
		}
	O.La = La_OER;
	O.Ce = Ce_OER;
	O.Pr = Pr_OER;
	O.Nd = Nd_OER;
	O.Sm = Sm_OER;
	O.Eu = Eu_OER;
	O.Gd = Gd_OER;
	O.Tb = Tb_OER;
	}
else
	{
	if((fp = fopen(file,"r"))==0)
		{
		sprintf(errbuf,"getoxides: cannot open file %s\n",file);
		Response = AfxMessageBox(errbuf,MB_OK,0);
		O.ErrorFlag = FILE_ERROR;
		return(O);
		}
	while((flag=fscanf(fp,"%s %lf",name,&ratio))!=EOF)
		{
		line ++;
		if(flag==0)
			{
			sprintf(errbuf,
				"getoxides: data read error in %s line %d\n",
				file, line);
			Response = AfxMessageBox(errbuf,MB_OK,0);
			O.ErrorFlag = FILE_ERROR;
			return(O);
			}
		else if(strncmp("La",name,2)==0)
			{ O.La = ratio; }
		else if(strncmp("Ce",name,2)==0)
			{ O.Ce = ratio; }
		else if(strncmp("Pr",name,2)==0)
			{ O.Pr = ratio; }
		else if(strncmp("Nd",name,2)==0)
			{ O.Nd = ratio; }
		else if(strncmp("Sm",name,2)==0)
			{ O.Sm = ratio; }
		else if(strncmp("Eu",name,2)==0)
			{ O.Eu = ratio; }
		else if(strncmp("Gd",name,2)==0)
			{ O.Gd = ratio; }
		else if(strncmp("Tb",name,2)==0)
			{ O.Tb = ratio; }
		}
	fclose(fp);
	}
return O;
}
