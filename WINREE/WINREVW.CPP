// winrevw.cpp : implementation of the CWinreeView class
//

#include "stdafx.h"
#include "winree.h"

#include "AnalysisDialog.h"
#include "DiagnosticDialog.h"
#include "winredoc.h"
#include "winrevw.h"
#include "reegraph.h"
#include "tableree.h"  
#include "..\\Deconv.src\\DcnvDefs.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CWinreeView

IMPLEMENT_DYNCREATE(CWinreeView, CScrollView)

BEGIN_MESSAGE_MAP(CWinreeView, CScrollView)
	//{{AFX_MSG_MAP(CWinreeView)
	ON_COMMAND(ID_CopyChi, OnCopyChi)
	ON_COMMAND(ID_EDIT_ANALYSISOPTIONS, OnEditAnalysisoptions)
	//}}AFX_MSG_MAP
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, CView::OnFilePrintPreview)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWinreeView construction/destruction

CWinreeView::CWinreeView()
{
}

CWinreeView::~CWinreeView()
{
if(GetDocument()->m_pDiag != NULL)
	{ GetDocument()->m_pDiag->DestroyWindow(); }
}

/////////////////////////////////////////////////////////////////////////////
// CWinreeView drawing

void CWinreeView::OnDraw(CDC* pDC)
{
extern int PrintPlot;
CWinreeDoc* pDoc = GetDocument();

if(pDoc->m_FileOpen == TRUE)
	{
	//	Draw the graph
	DrawREE(pDoc,pDC,this); 
	//	Annotate the page and graph.
	TableREE(pDoc,pDC,this);

	if(PrintPlot == TRUE) { OnFilePrint(); }
	}
return;
}

/////////////////////////////////////////////////////////////////////////////
// CWinreeView printing

BOOL CWinreeView::OnPreparePrinting(CPrintInfo* pInfo)
{                    
extern int PrintPlot;
BOOL Flag;
if(PrintPlot == TRUE)
	{
	if(pInfo->m_bPreview == FALSE)
		{ pInfo->m_bPreview = TRUE; }
	PrintPlot = FALSE;
	Flag =  DoPreparePrinting(pInfo);  
	pInfo->m_bPreview = FALSE; 
	} 
else
	{ Flag =  DoPreparePrinting(pInfo); }

return Flag;
}

void CWinreeView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{                                             
GetDocument()->m_sizeDoc = CSize(8500,11000);      
SetScrollSizes(MM_HIENGLISH,GetDocument()->m_sizeDoc);
}

void CWinreeView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{                                                      
extern int AutoExit;
GetDocument()->m_sizeDoc = CSize(6000,7764);      
SetScrollSizes(MM_HIENGLISH,GetDocument()->m_sizeDoc);     

if(AutoExit == TRUE) { _exit(0); }
	// TODO: add cleanup after printing
}




/////////////////////////////////////////////////////////////////////////////
// CWinreeView diagnostics

#ifdef _DEBUG
void CWinreeView::AssertValid() const
{
	CView::AssertValid();
}

void CWinreeView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CWinreeDoc* CWinreeView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CWinreeDoc)));
	return (CWinreeDoc*) m_pDocument;
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CWinreeView message handlers
void CWinreeView::OnInitialUpdate()
{
char	ErrBuf[512];
CWinreeDoc* pDoc = GetDocument();

sprintf(ErrBuf,
	"m_ShowDiagnostics = %ld m_pDiag = %ld",
	 pDoc->m_ShowDiagnostics,
	 pDoc->m_pDiag);
MessageBox(ErrBuf,"View",MB_OK);

if(pDoc->m_ShowDiagnostics == TRUE)
	{
	if(pDoc->m_pDiag == NULL)
		{
		pDoc->m_pDiag = new DiagnosticDialog(this);
		pDoc->m_pDiag->Create(IDD_DiagnosticDialog,this);
		SetActiveWindow();
		}
	else
		{ pDoc->m_pDiag->SetActiveWindow(); }
	pDoc->m_pDiag->m_DiagnosticList.AddString(pDoc->m_RunMessage);
	pDoc->m_pDiag->UpdateData(FALSE);
	} 

pDoc->m_sizeDoc = CSize(6000,7764);   
SetScrollSizes(MM_HIENGLISH,GetDocument()->m_sizeDoc);

if(pDoc->m_FileOpen == TRUE)
	{ pDoc->AnalyzeData(); }

return;
}


void CWinreeView::OnCopyChi()
{
CWinreeDoc* pDoc = GetDocument();
int i;
HGLOBAL hData;
char *Buffer;
char TmpBuf[100]; 

if(pDoc->m_FileOpen != TRUE)
	{ return; }

if((hData = GlobalAlloc(GPTR,100*100)) == NULL)
	{
	AfxMessageBox("Error! Cannot allocate memnory for clipboard!",MB_OK,0);
	return;
	}
Buffer = (char *)GlobalLock(hData);

for(i=0;i<pDoc->m_theNChi;i++)
	{
	sprintf(TmpBuf,"%5d %8.3lf\n",pDoc->m_theMass[i],pDoc->m_theIndChi[i]);
	strcat(Buffer,TmpBuf);
	}

OpenClipboard();
EmptyClipboard();
SetClipboardData(CF_TEXT,hData);
CloseClipboard();
return;
}

void CWinreeView::OnEditAnalysisoptions() 
{
CWinreeDoc* pDoc = GetDocument();
AnalysisDialog theDialog(this);

if(theDialog.DoModal() == IDOK)
	{
	//	Set the information on Pass operation
	if(theDialog.m_DoPass1)
		{ pDoc->m_DoPass1 = TRUE; }
	else
		{ pDoc->m_DoPass1 = FALSE; }
	if(theDialog.m_DoPass2)
		{ pDoc->m_DoPass2 = TRUE; }
	else
		{ pDoc->m_DoPass2 = FALSE; }
	if(theDialog.m_DoPass3)
		{ pDoc->m_DoPass3 = TRUE; }
	else
		{ pDoc->m_DoPass3 = FALSE; }
	//	Set the files to write
	if(theDialog.m_DoWritePPMData)
		{ pDoc->m_WritePPMData = TRUE; }
	else
		{ pDoc->m_WritePPMData = FALSE; }
	if(theDialog.m_DoWriteCountsData)
		{ pDoc->m_WriteCountsData = TRUE; }
	else
		{ pDoc->m_WriteCountsData = FALSE; }
	if(theDialog.m_DoWriteNormData)
		{ pDoc->m_WriteNormData = TRUE; }
	else
		{ pDoc->m_WriteNormData = FALSE; }
	//	Are we showing Diagnostics?
	if(theDialog.m_DoOpenDiagnosticDialog)
		{
		pDoc->m_ShowDiagnostics = TRUE;
		if(pDoc->m_pDiag == NULL)
			{
			pDoc->m_pDiag = new DiagnosticDialog(this);
			pDoc->m_pDiag->Create(IDD_DiagnosticDialog,this);
			SetActiveWindow();
			}
		else
			{ pDoc->m_pDiag->SetActiveWindow(); }
		pDoc->m_pDiag->m_DiagnosticList.AddString(pDoc->m_RunMessage);
		pDoc->m_pDiag->UpdateData(FALSE);
		}
	}

return;
}

void CWinreeView::DiagnosticsDone()
{
CWinreeDoc* pDoc = GetDocument();

pDoc->m_pDiag = NULL;
pDoc->m_ShowDiagnostics = FALSE;
SetActiveWindow();

return;
}

