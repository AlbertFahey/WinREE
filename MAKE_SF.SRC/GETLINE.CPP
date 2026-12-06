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
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *			By A.J. Fahey
 *		Oct. 1985
 *
 */
#include <stdio.h>

int getline(FILE *fp, char *s)
{
int i=0;
char buf;

while((buf=getc(fp))!='\n' && buf!=EOF) 
	{ s[i]=buf; i++; }
	s[i]='\0';
return((int)buf);
}
