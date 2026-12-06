/* 
 *	Tests to see if 'test' is contained within 'string'
 *	and returns the position of the first letter of
 *	'test' in 'string'.
 *
 *	Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
 *
 *	Author: Albert J. Fahey		Sept. 1987
 */ 
#include <string.h>

int instring(char *test,char *string)
{
unsigned long i;
for(i=0;i<strlen(string);i++)
	{ if(strncmp(test,&string[i],strlen(test))==0) return (i+1); }
return(-1);
}
