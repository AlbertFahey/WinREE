#include <math.h>                                                                         
#include <string.h>
#include <time.h>
#include "stdafx.h"
#include "winree.h"

#include "DiagnosticDialog.h"
#include "winredoc.h"
#include "winrevw.h"
#include "reegraph.h"
#include "tableree.h"

void TableREE(CWinreeDoc* pDoc, CDC* pDC, CWnd *pVw)
{       
int	i, j;        
char  *buf;                         
char theBuf[512];
float yScale, xScale;
float xInches, yInches;
static char *theREE[] = { "La", "Ce", "Pr", "Nd",   "", "Sm", "Eu", "Gd", 
			  "Tb", "Dy", "Ho", "Er", "Tm", "Yb", "Lu" };
int N_theREE = 15;			 
int WasPrinted[100];
CFont theBigFont, theMedFont, theSymbolFont, *p_theOldFont;
static char Font[]="Switzerland";
int FontWidth = (int)((4.0/11.0*pDoc->m_sizeDoc.cy)/32);
int FontHeight = (int)(FontWidth*2.5);
theBigFont.CreateFont(FontHeight,FontWidth,0,
		    0,FW_REGULAR,0,0,
		    0,ANSI_CHARSET,OUT_DEVICE_PRECIS,
		    CLIP_CHARACTER_PRECIS,PROOF_QUALITY,
	     	    VARIABLE_PITCH|TMPF_TRUETYPE,Font);
theMedFont.CreateFont(FontHeight/2,FontWidth/2,0,
		    0,FW_REGULAR,0,0,
		    0,ANSI_CHARSET,OUT_DEVICE_PRECIS,
		    CLIP_CHARACTER_PRECIS,PROOF_QUALITY,
	     	    VARIABLE_PITCH|TMPF_TRUETYPE,Font);
theSymbolFont.CreateFont(FontHeight/2,FontWidth/2,0,
		    0,FW_REGULAR,0,0,
		    0,ANSI_CHARSET,OUT_DEVICE_PRECIS,
		    CLIP_CHARACTER_PRECIS,PROOF_QUALITY,
	     	    VARIABLE_PITCH|TMPF_TRUETYPE,"Symbol");
//	Initialize variables.
yScale = (float)(pDoc->m_sizeDoc.cy/11.0);
xScale = (float)(pDoc->m_sizeDoc.cx/8.5);    

p_theOldFont = pDC->SelectObject(&theBigFont);		   
pDC->SetBkMode(TRANSPARENT);	    

//	The Graph Label
pDC->SetTextAlign(TA_CENTER|TA_BASELINE);
xInches = (float) 4.25;
yInches = (float)-0.75;
pDC->TextOut((int)(xScale*xInches),(int)(yScale*yInches),
	pDoc->m_SampleDesc,strlen(pDoc->m_SampleDesc));
//	The Page Label
pDC->SetTextAlign(TA_RIGHT|TA_TOP);
xInches = (float) 7.75;
yInches = (float)-0.25;
pDC->TextOut((int)(xScale*xInches),(int)(yScale*yInches),
	pDoc->m_BaseName,strlen(pDoc->m_BaseName));
//	The Page footers.                  
pDC->SelectObject(&theMedFont);		   
pDC->SetTextAlign(TA_LEFT|TA_BOTTOM);
xInches = (float) 1.0;
yInches = (float)-10.0;         
buf = "National Institute of Standards and Technology";
pDC->TextOut((int)(xScale*xInches),(int)(yScale*yInches),buf,strlen(buf));

pDC->SetTextAlign(TA_LEFT|TA_TOP);
xInches = (float) 1.0;
yInches = (float)-10.05;         
buf = "REE Program V1.2(32) by A.J. Fahey";
pDC->TextOut((int)(xScale*xInches),(int)(yScale*yInches),buf,strlen(buf));

pDC->SetTextAlign(TA_RIGHT|TA_BOTTOM);
xInches = (float) 7.75;
yInches = (float)-10.0;
time_t theTime;
time(&theTime);
pDC->TextOut((int)(xScale*xInches),(int)(yScale*yInches),ctime(&theTime),24);

//	Print the information on the measurement.
TEXTMETRIC theMetric;
pDC->GetOutputTextMetrics(&theMetric);
int X, Y;
int yNextLine = (int)(theMetric.tmHeight*1.2);
int xCharWidth = theMetric.tmMaxCharWidth;                 
//	The Date
pDC->SetTextAlign(TA_RIGHT|TA_TOP);
xInches = (float) 2.5;
yInches = (float)-5.5;         
X = (int)(xScale*xInches);
Y = (int)(yScale*yInches);
sprintf(theBuf,"Date of Measurement: ");
pDC->TextOut(X,Y,theBuf,strlen(theBuf)); 
pDC->SetTextAlign(TA_LEFT|TA_TOP);
pDC->TextOut(X,Y,pDoc->m_Date,strlen(pDoc->m_Date));
//	The Reference Element 
Y -= yNextLine;
pDC->SetTextAlign(TA_RIGHT|TA_TOP);
sprintf(theBuf,"Referenced to %s ",pDoc->m_Reference);
pDC->TextOut(X,Y,theBuf,strlen(theBuf)); 
pDC->SetTextAlign(TA_LEFT|TA_TOP);               
sprintf(theBuf,"at %.2f ppm wt.",pDoc->m_ppmRefAbund);
pDC->TextOut(X,Y,theBuf,strlen(theBuf)); 
//	The Mineral Type           
Y -= yNextLine;
pDC->SetTextAlign(TA_RIGHT|TA_TOP);
sprintf(theBuf,"Mineral Type: ");
pDC->TextOut(X,Y,theBuf,strlen(theBuf)); 
pDC->SetTextAlign(TA_LEFT|TA_TOP);               
sprintf(theBuf,"%s",pDoc->m_MineralType);
pDC->TextOut(X,Y,theBuf,strlen(theBuf)); 
//	Oxide Factor
xInches = (float) 5.75;
yInches = (float)-5.5;         
X = (int)(xScale*xInches);
Y = (int)(yScale*yInches);
pDC->SetTextAlign(TA_RIGHT|TA_TOP);
sprintf(theBuf,"Oxide Factor = ");
pDC->TextOut(X,Y,theBuf,strlen(theBuf)); 
pDC->SetTextAlign(TA_LEFT|TA_TOP);               
sprintf(theBuf,"%.3f",pDoc->m_OxideFactor);
pDC->TextOut(X,Y,theBuf,strlen(theBuf)); 
//	Chi squared of fit
Y -= yNextLine;                            
pDC->SelectObject(&theSymbolFont);		   
pDC->SetTextAlign(TA_RIGHT|TA_TOP);
sprintf(theBuf,"c");                     
pDC->TextOut(X-theMetric.tmAveCharWidth*2,Y,theBuf,strlen(theBuf));           
pDC->SelectObject(&theMedFont);		 
sprintf(theBuf,"² = ");                       
pDC->TextOut(X+theMetric.tmAveCharWidth,Y,theBuf,strlen(theBuf)); 
pDC->SetTextAlign(TA_LEFT|TA_TOP);               
sprintf(theBuf,"%.3f",pDoc->m_Chi);
pDC->TextOut(X+theMetric.tmAveCharWidth,Y,theBuf,strlen(theBuf));
//	The Normalization file
Y -= yNextLine;
pDC->SetTextAlign(TA_RIGHT|TA_TOP);
sprintf(theBuf,"Normalization File: ");
pDC->TextOut(X,Y,theBuf,strlen(theBuf)); 
pDC->SetTextAlign(TA_LEFT|TA_TOP);               
sprintf(theBuf,"%s",pDoc->m_StdFile);
pDC->TextOut(X,Y,theBuf,strlen(theBuf));  
//	Draw two seperator lines
X = (int)(xScale *  2.5);
Y = (int)(yScale * -5.35);
pDC->MoveTo(X,Y);         
X = (int)(xScale * 6.0);
pDC->LineTo(X,Y);  
X = (int)(xScale *  2.5);
Y = (int)(yScale * -6.25);
pDC->MoveTo(X,Y);         
X = (int)(xScale * 6.0);
pDC->LineTo(X,Y);  
//	Print the Data.           
int  Yleft = (int)(yScale*-6.5);
int Yright = (int)(yScale*-6.5);
int  Xleft = (int)(xScale*1.5);
int Xright = (int)(xScale*4.75);
for(j=0;j<pDoc->m_N_Elements;j++)
	{ WasPrinted[j] = FALSE; }
X = Xright;             
Y = Yright;
for(i=0;i<N_theREE;i++)
	{                            
	for(j=0;j<pDoc->m_N_Elements;j++)
		{
		if(strcmp(theREE[i],pDoc->m_ElementName[j]) == 0)
			{
			if(WasPrinted[j] == FALSE)
				{
	                        pDC->SetTextAlign(TA_RIGHT|TA_BASELINE);
	                        //	The element Name
				sprintf(theBuf,"%s   ",pDoc->m_ElementName[j]);
				pDC->TextOut(X,Y,theBuf,strlen(theBuf));
				//	The abundance in ppm
				sprintf(theBuf,"%.3f",pDoc->m_ppmAbund[j]);
				pDC->TextOut(X+xCharWidth*8,Y,theBuf,strlen(theBuf));
				//	The error in ppm
				pDC->SetTextAlign(TA_LEFT|TA_BASELINE);
				sprintf(theBuf," ± %.3f",pDoc->m_ppmError[j]);
				pDC->TextOut(X+xCharWidth*8,Y,theBuf,strlen(theBuf));
				Y -= yNextLine;
				WasPrinted[j] = TRUE;
				}
			}
		}
	}
X = Xleft;             
Y = Yleft;
for(i=0;i<N_theREE;i++)
	{                            
	for(j=0;j<pDoc->m_N_Elements;j++)
		{
		if(strcmp(theREE[i],pDoc->m_ElementName[j]) != 0)
			{
			if(WasPrinted[j] == FALSE)
				{
				pDC->SetTextAlign(TA_RIGHT|TA_BASELINE);
	                        //	The element Name
				sprintf(theBuf,"%s   ",pDoc->m_ElementName[j]);
				pDC->TextOut(X,Y,theBuf,strlen(theBuf));
				//	The abundance in ppm
				sprintf(theBuf,"%.3f",pDoc->m_ppmAbund[j]);
				pDC->TextOut(X+xCharWidth*8,Y,theBuf,strlen(theBuf));
				//	The error in ppm
				pDC->SetTextAlign(TA_LEFT|TA_BASELINE);
				sprintf(theBuf," ± %.3f",pDoc->m_ppmError[j]);
				pDC->TextOut(X+xCharWidth*8,Y,theBuf,strlen(theBuf));
				Y -= yNextLine;
				WasPrinted[j] = TRUE;
				}
			}
		}
	}
// Clean up the objects that were created   
pDC->SelectObject(p_theOldFont);
theMedFont.DeleteObject();
theBigFont.DeleteObject();
theSymbolFont.DeleteObject();
return;
}