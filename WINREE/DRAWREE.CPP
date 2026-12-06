#include <math.h>                                                                         
#include <string.h>
#include "stdafx.h"
#include "winree.h"
#include "../winree/resource.h"
#include "AnalysisDialog.h"
#include "DiagnosticDialog.h"
#include "winredoc.h"
#include "winrevw.h"
#include "reegraph.h"

void DrawREE(CWinreeDoc* pDoc, CDC* pDC, CWnd *pVw)
{
int		i, j;
char	buf[512];
float	xDataHigh, xDataLow,
		yDataHigh, yDataLow;
float	mx, bx,
		my, by; 
float	y;
int		X, Y;
int		xLogicalHigh, xLogicalLow,
		yLogicalHigh, yLogicalLow;
static char *theElement[] = {	"Cr", "Ba",  "V", "Sr", "Nb", "Ti",  "Y", "Sc", "Hf", "Zr",
				  "", "La", "Ce", "Pr", "Nd",   "", "Sm", "Eu", "Gd", "Tb",
				"Dy", "Ho", "Er", "Tm", "Yb", "Lu" };
const int N_ElementsToPlot = 26;                          

//	These are the "logical" limits of the graph region.	
 xLogicalLow = (int)((float)pDoc->m_sizeDoc.cx/8.5);
xLogicalHigh = (int)((float)pDoc->m_sizeDoc.cx*7.0/8.5);
 yLogicalLow = (int)((float)pDoc->m_sizeDoc.cy*(-5.0)/11.0);
yLogicalHigh = (int)((float)pDoc->m_sizeDoc.cy*(-1.0)/11.0); 

//	Find/Set the limits of the data to be shown.
 xDataLow = (float)-1.0;
xDataHigh = (float)26.0;
float Tmp1, Tmp2;                                                             
int flag = 0;
yDataHigh = yDataLow = (float)1.0;
for(i=0;i<N_ElementsToPlot;i++)
	{
	for(j=0;j<pDoc->m_N_Elements;j++)
		{     
		if((strcmp(theElement[i],pDoc->m_ElementName[j])==0)&&(pDoc->m_NormAbund[j]>0.0))
			{
			if(pDoc->m_NormAbund[j] > 0.0)
				{                           
				Tmp1 = (float)log10(pDoc->m_NormAbund[j]+pDoc->m_NormError[j]);
				Tmp2 = (float)log10(pDoc->m_NormAbund[j]);
				}
			else
				{
				Tmp1 = (float)log10(pDoc->m_NormError[j]);
				Tmp2 = (float)0.0;
				}
			if(flag == 0)
				{ yDataHigh = Tmp1; yDataLow = Tmp2; flag = 1; }
			if(Tmp1 > yDataHigh)
				{ yDataHigh = Tmp1; }
			if(Tmp2 < yDataLow)
				{ yDataLow = Tmp2; }
			}
		}
}
yDataHigh = ceil(yDataHigh);
 yDataLow = floor(yDataLow);
if(fabs(yDataHigh-yDataLow) <= 1.0)		// Check to span at least two decades.
	{ yDataHigh += (float)1.0; yDataLow -= (float)1.0; }     
//	Now calculate the transformation.			
mx = (float)(xLogicalHigh - xLogicalLow)/(xDataHigh - xDataLow);
bx = (float)xLogicalHigh - mx*xDataHigh;

my = (float)(yLogicalHigh - yLogicalLow)/(yDataHigh - yDataLow);
by = (float)yLogicalHigh - my*yDataHigh;               

//	Draw the frame.
pDC->MoveTo(xLogicalLow,yLogicalLow);
pDC->LineTo(xLogicalHigh,yLogicalLow);		// Bottom Side
pDC->LineTo(xLogicalHigh,yLogicalHigh);		// Right Side
pDC->LineTo(xLogicalLow,yLogicalHigh);		// Top Side
pDC->LineTo(xLogicalLow,yLogicalLow);		// Left Side
pDC->MoveTo((int)(mx*10+bx),yLogicalLow);	// Center Divide.
pDC->LineTo((int)(mx*10+bx),yLogicalHigh);
/*
 *	Draw the X-axis ticks.
 */
CFont	theBigFont,
	*p_theOldFont;                                      
static char Font[]="Switzerland";
int FontWidth = (yLogicalHigh-yLogicalLow)/64;
int FontHeight = (int)(FontWidth*2.5);
theBigFont.CreateFont(FontHeight,FontWidth,0,
		    0,FW_REGULAR,0,0,
		    0,ANSI_CHARSET,OUT_DEVICE_PRECIS,
		    CLIP_CHARACTER_PRECIS,PROOF_QUALITY,
	     	    VARIABLE_PITCH|TMPF_TRUETYPE,Font);
p_theOldFont = pDC->SelectObject(&theBigFont);		   
pDC->SetBkMode(TRANSPARENT);	
pDC->SetTextAlign(TA_CENTER|TA_TOP);
int	xTickLength=(yLogicalHigh-yLogicalLow)/40;
for(i=0;i<N_ElementsToPlot;i++)
	{
	X = (int)(mx*i+bx);
	pDC->MoveTo(X,yLogicalLow);
	if(*theElement[i] != NULL)
		{ 
		pDC->LineTo(X,yLogicalLow+xTickLength); 
		pDC->TextOut(X,yLogicalLow-xTickLength/2,theElement[i],strlen(theElement[i]));
		}
	}
//	Axis labels and tick marks
float	yMajorTick, 
	yMinorTick;
int	yTickLength=(xLogicalHigh-xLogicalLow)/100;        
CFont	theSmallFont;
theSmallFont.CreateFont(FontHeight*3/4,FontWidth*3/4,0,
		    0,FW_REGULAR,0,0,
		    0,ANSI_CHARSET,OUT_DEVICE_PRECIS,
		    CLIP_CHARACTER_PRECIS,PROOF_QUALITY,
	     	    VARIABLE_PITCH|TMPF_TRUETYPE,Font);
//	Create the Y-axis label	text     	   
CFont	theVFont;
theVFont.CreateFont(FontHeight*2,FontWidth*2,2700,
		    2700,FW_REGULAR,0,0,
		    0,ANSI_CHARSET,OUT_DEVICE_PRECIS,
		    CLIP_CHARACTER_PRECIS,PROOF_QUALITY,
	     	    VARIABLE_PITCH|TMPF_TRUETYPE,Font);
pDC->SelectObject(&theVFont);		   
pDC->SetTextAlign(TA_CENTER|TA_BASELINE);
pDC->TextOut(xLogicalLow/2,(yLogicalLow+yLogicalHigh)/2,
	"Normalized Abundance",strlen("Normalized Abundance"));
/*
 *	The log axis (Y) tick marks.
 */                                                
for(yMajorTick=yDataLow; yMajorTick<yDataHigh; yMajorTick++)
	{                               
	Y = (int)(my*yMajorTick+by);
	pDC->SelectObject(&theBigFont);		   
	pDC->SetTextAlign(TA_RIGHT|TA_TOP);
	pDC->TextOut(xLogicalLow-yTickLength*2,Y,"10",strlen("10"));
	sprintf(buf,"%.0f",yMajorTick);                                      
	pDC->SelectObject(&theSmallFont);		   
	pDC->SetTextAlign(TA_LEFT|TA_BASELINE);
	pDC->TextOut(xLogicalLow-yTickLength*2,Y,buf,strlen(buf));
	for(yMinorTick=(float)1.0; yMinorTick<10.0; yMinorTick++)
		{
		y = (float)log10(yMinorTick)+yMajorTick;
		Y = (int)(my*y+by);
		pDC->MoveTo(xLogicalLow,Y);            
		if(yMinorTick<2.0)
			{ pDC->LineTo(xLogicalLow+yTickLength*2,Y); }
		else
			{ pDC->LineTo(xLogicalLow+yTickLength,Y); }	
		pDC->MoveTo(xLogicalHigh,Y);            
		if(yMinorTick<2.0)
			{ pDC->LineTo(xLogicalHigh-yTickLength*2,Y); }
		else
			{ pDC->LineTo(xLogicalHigh-yTickLength,Y); }	
		}
	}
Y = (int)(my*yMajorTick+by);			// The top-most tick label.
pDC->SelectObject(&theBigFont);		   
pDC->SetTextAlign(TA_RIGHT|TA_TOP);
pDC->TextOut(xLogicalLow-yTickLength*2,Y,"10",strlen("10"));
sprintf(buf,"%.0f",yMajorTick);                                      
pDC->SelectObject(&theSmallFont);		   
pDC->SetTextAlign(TA_LEFT|TA_BASELINE);
pDC->TextOut(xLogicalLow-yTickLength*2,Y,buf,strlen(buf));
//	Plot the data                  
#define	PRESENT		1
#define NOT_PRESENT	0
int	SymbolSize = (xLogicalHigh-xLogicalLow)/100;
int	yBarHigh, yBarLow,
	xBarLeft, xBarRight;
int	thisElement[N_ElementsToPlot],
	thisPosition[N_ElementsToPlot];
CBrush  theBrush, *p_theOldBrush;
theBrush.CreateSolidBrush(RGB(0,0,0));
p_theOldBrush = pDC->SelectObject(&theBrush);
for(i=0;i<N_ElementsToPlot;i++)
	{
	thisElement[i] = NOT_PRESENT;
	for(j=0;j<pDoc->m_N_Elements;j++)
		{     
		if(strcmp(theElement[i],pDoc->m_ElementName[j])==0)
		   	{  
           	if(pDoc->m_NormAbund[j] > 0.0)
           		{
	            //	The point itself.
	            X = (int)(mx*i+bx);
	            Y = (int)(my*log10(pDoc->m_NormAbund[j])+by);
	            pDC->MoveTo(X,Y);           
	            pDC->Ellipse(X-SymbolSize,Y+SymbolSize,X+SymbolSize,Y-SymbolSize);
	            thisElement[i] = PRESENT;
	            thisPosition[i] = Y;	                                              
		        // 	The error bars.
	            if(pDoc->m_NormAbund[j]-pDoc->m_NormError[j] >= pow((float)10.0,yDataLow))
	                {                  
					yBarLow = (int)(my*log10(pDoc->m_NormAbund[j]-pDoc->m_NormError[j])+by);
					yBarHigh = (int)(my*log10(pDoc->m_NormAbund[j]+pDoc->m_NormError[j])+by);                		
	                xBarLeft = (int)(mx*((float)i-0.25)+bx);
	                xBarRight = (int)(mx*((float)i+0.25)+bx);
	                X = (int)(mx*i+bx);
	                pDC->MoveTo(xBarLeft,yBarLow);	// The lower cross-bar.
	                pDC->LineTo(xBarRight,yBarLow);
	                pDC->MoveTo(X,yBarLow);		// The Main verticle bar.
	                pDC->LineTo(X,yBarHigh);        
	                pDC->MoveTo(xBarLeft,yBarHigh);	// The upper cross-bar.
	                pDC->LineTo(xBarRight,yBarHigh);            
	                }
	            else if(pDoc->m_NormAbund[j] >= pow((float)10.0,yDataLow))
	                {          
	                yBarLow = (int)(my*yDataLow+by);
	                yBarHigh = (int)(my*log10(pDoc->m_NormAbund[j]+pDoc->m_NormError[j])+by);                		
	                xBarLeft = (int)(mx*((float)i-0.25)+bx);
	                xBarRight = (int)(mx*((float)i+0.25)+bx);
	                X = (int)(mx*i+bx);
	                pDC->MoveTo(X,yBarLow);		// The Main verticle bar.
	                pDC->LineTo(X,yBarHigh);        
	                pDC->MoveTo(xBarLeft,yBarHigh);	// The upper cross-bar.
	                pDC->LineTo(xBarRight,yBarHigh);            
	                }
	            else
	                {
					yBarLow = (int)(my*yDataLow+by);
					yBarHigh = (int)(my*log10(pDoc->m_NormError[j])+by);                		
	                xBarLeft = (int)(mx*((float)i-0.25)+bx);
	                xBarRight = (int)(mx*((float)i+0.25)+bx);
	                X = (int)(mx*i+bx);
	                pDC->MoveTo(X,yBarLow);		// The Main verticle bar.
	                pDC->LineTo(X,yBarHigh);        
	                pDC->MoveTo(xBarLeft,yBarHigh);	// The upper cross-bar.
	                pDC->LineTo(xBarRight,yBarHigh);            
	                }
				}	                  
			}
		}       
	}
//	Now draw the lines between the points.
for(i=1;i<N_ElementsToPlot;i++)
	{
	if(thisElement[i] == PRESENT && thisElement[i-1] == PRESENT)
		{
		pDC->MoveTo((int)(mx*i+bx),thisPosition[i]);
		pDC->LineTo((int)(mx*(i-1)+bx),thisPosition[i-1]);
		}
	if(strcmp(theElement[i],"Sm") == 0)
		{
		if(thisElement[i-2] == PRESENT)
			{
			pDC->MoveTo((int)(mx*i+bx),thisPosition[i]);
			pDC->LineTo((int)(mx*(i-2)+bx),thisPosition[i-2]);
			}
		}
	}
// Clean up the objects that were created 
pDC->SelectObject(p_theOldFont);
pDC->SelectObject(p_theOldBrush);
theVFont.DeleteObject();
theBigFont.DeleteObject();
theSmallFont.DeleteObject();
theBrush.DeleteObject();
return;		
}
	
