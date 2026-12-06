// winredoc.cpp : implementation of the CWinreeDoc class
//
#include <stdio.h>
#include "stdafx.h"
#include "winree.h"
#include "AnalysisDialog.h"
#include "DiagnosticDialog.h"
#include "winredoc.h"

#include "..\\Deconv.src\\DcnvDefs.h"
#include "..\\Ree_Abun.src\\AbunDefs.h"
#include "..\\Norm.src\\NormDefs.h" 


#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWinreeDoc

IMPLEMENT_DYNCREATE(CWinreeDoc, CDocument)

BEGIN_MESSAGE_MAP(CWinreeDoc, CDocument)
	//{{AFX_MSG_MAP(CWinreeDoc)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWinreeDoc construction/destruction

CWinreeDoc::CWinreeDoc()
{
// TODO: add one-time construction code here

//	Diagnostic Dialog Settings
m_ShowDiagnostics = GetProfileInt("Diagnostics","Show",1);
m_pDiag = NULL;

m_sizeDoc = CSize(6000,7764); 
sprintf(m_StdFile,"CI.ABU");		// The default initialization.

m_RunMessage = "Starting New Document!";
}

CWinreeDoc::~CWinreeDoc()
{
CWinApp* pApp = AfxGetApp();
pApp->WriteProfileInt("Diagnostics","Show",m_ShowDiagnostics);
}

BOOL CWinreeDoc::OnNewDocument()
{       
//if (!CDocument::OnNewDocument())
//	return FALSE;
	//
	// Add reinitialization code here 
	//
//return TRUE;
return FALSE;
}                  

void CWinreeDoc::InitDocument()
{ 
return;
}

/////////////////////////////////////////////////////////////////////////////
// CWinreeDoc serialization

void CWinreeDoc::Serialize(CArchive& ar)
{
CFile *pFile = ar.GetFile();
extern int AutoRun; 
extern char theFileName[512];			 

if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
else
	{
	sprintf(m_RawFile,"%s",pFile->GetFileName());
	sprintf(m_BaseName,"%s",pFile->GetFileTitle());
	sprintf(m_CountsFile,"%s.cnt",m_BaseName);
	sprintf(m_ppmFile,"%s.ppm",m_BaseName);
	sprintf(m_NormFile,"%s.nrm",m_BaseName);
	AutoRun = FALSE;
	m_FileOpen = TRUE;
	}
return;
}


/////////////////////////////////////////////////////////////////////////////
// CWinreeDoc diagnostics

#ifdef _DEBUG
void CWinreeDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CWinreeDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CWinreeDoc commands

void CWinreeDoc::AnalyzeData()
{
int		i;
char	buf[BUFSIZ];
int		ErrorFlag;

//	Deconvolve the raw counts.
ErrorFlag = DcnvMain(this);	

if(ErrorFlag <0)
	{
	sprintf(buf,"Deconvolution error for file: %s",m_RawFile);
	AfxMessageBox(buf,MB_OK,0);
	return;
	}
else
	{ 
	SetTitle(m_BaseName);
	extern double theIndChi[N_ROWS];
	extern int theNChi;
	extern int theMass[N_ROWS];
	m_theNChi = theNChi;
	for(i=0;i<theNChi;i++)
		{ m_theIndChi[i] = theIndChi[i]; m_theMass[i] = theMass[i]; } 
	}
//	Obtain the elemental abundances in ppm wt.       
ErrorFlag = AbunMain(this);

if(ErrorFlag < 0)
	{
	sprintf(buf,"Abundance Calculation error for file: %s",m_CountsFile);
	AfxMessageBox(buf,MB_OK,0);
	return;
	}         
//	Now compute the normalized abundances.
ErrorFlag = NormMain(this);

if(ErrorFlag < 0)
	{
	sprintf(buf,"Normalization error for file: %s",m_ppmFile);
	AfxMessageBox(buf,MB_OK,0);
	return;
	}
//
//	Now read the reduced data from the files.
//
//	Read the PPM data for the table         
FILE *fp;
if((fp = fopen(m_ppmFile,"r"))==NULL)
	{
	sprintf(buf,"DOC: Cannot open file: \"%s\"",m_ppmFile);
	AfxMessageBox(buf,MB_OK,0);
	return;
	}                                            
getline(fp,m_Date);
getline(fp,m_SampleDesc);               
i=0;
while((ErrorFlag=fscanf(fp,"%s %f %f",m_ElementName[i],&m_ppmAbund[i],&m_ppmError[i]))!=EOF)
	{
	if(ErrorFlag < 3)
		{
		sprintf(buf,"Error Reading file: \"%s\" at line: %d",m_ppmFile,i+1);
		AfxMessageBox(buf,MB_OK,0);
		return;
		}
	else
		{ i++; }
	}
m_N_Elements = i;
fclose(fp);

// Read the normalized data for plotting	
if((fp = fopen(m_NormFile,"r"))==NULL)
	{
	sprintf(buf,"Cannot open file: \"%s\"",m_NormFile);
	AfxMessageBox(buf,MB_OK,0);
	// OnNewDocument();
	return;
	} 
getline(fp,m_Date);
getline(fp,m_SampleDesc);               
i=0;
while((ErrorFlag=fscanf(fp,"%s %f %f",m_ElementName[i],&m_NormAbund[i],&m_NormError[i]))!=EOF)
	{
	if(ErrorFlag < 3)
		{
		sprintf(buf,"Error Reading file: \"%s\" at line: %d",m_NormFile,i+1);
		AfxMessageBox(buf,MB_OK,0);
		return;
		}
	else
		{ i++; }
	}
m_N_Elements = i;
fclose(fp);          
m_FileOpen = TRUE; 
return;
}

void CWinreeDoc::ShowDiag(char *s)
{
if(m_ShowDiagnostics)
	{ if(m_pDiag != NULL ) m_pDiag->m_DiagnosticList.AddString(s); }
return;
}
