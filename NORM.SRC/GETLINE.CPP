/*
 *	getline(fp,s) FILE *fp; char *s;
 *
 *	-getline reads entire lines from files opened
 *	 by fp=fopen(filename);  It works in a similar way to
 *	 getc() except it puts the line into a string 's'.
 *
 *	-getline returns EOF (defined in stdio.h) when it
 *	 encounters the end-of-file.
 *
 *			By A.J. Fahey
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *		Oct. 1985
 *
 */

# include <stdio.h>

getline(fp,s)
FILE *fp;
char *s;
{
register i=0;
char buf;

while((buf=getc(fp))!='\n' && buf!=EOF) { s[i]=buf; i++; }
	s[i]='\0';
return (int)(buf);
}
