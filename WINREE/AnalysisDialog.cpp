// AnalysisDialog.cpp : implementation file
//

#include "stdafx.h"
#include "winree.h"
#include "AnalysisDialog.h"
#include "DiagnosticDialog.h"
#include "winredoc.h"
#include "winrevw.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// AnalysisDialog dialog


AnalysisDialog::AnalysisDialog(CWnd* pParent /*=NULL*/)
	: CDialog(AnalysisDialog::IDD, pParent)
{
CWinreeDoc* pDoc = ((CWinreeView*)pParent)->GetDocument();
	//{{AFX_DATA_INIT(AnalysisDialog)
	m_NormFileName = _T("");
	m_StartupDataDir = _T("");
	//}}AFX_DATA_INIT
return;
}


void AnalysisDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(AnalysisDialog)
	DDX_Control(pDX, IDC_WritePPMData, m_WritePPMData);
	DDX_Control(pDX, IDC_WriteNormData, m_WriteNormData);
	DDX_Control(pDX, IDC_WriteCountsData, m_WriteCountsData);
	DDX_Control(pDX, IDC_OpenDiagnosticsDialog, m_OpenDiagnosticDialog);
	DDX_Control(pDX, IDC_DoPass3, m_Pass3);
	DDX_Control(pDX, IDC_DoPass2, m_Pass2);
	DDX_Control(pDX, IDC_DoPass1, m_Pass1);
	DDX_Text(pDX, IDC_NormFile, m_NormFileName);
	DDX_Text(pDX, IDC_StartupDataDir, m_StartupDataDir);
	//}}AFX_DATA_MAP

}


BEGIN_MESSAGE_MAP(AnalysisDialog, CDialog)
	//{{AFX_MSG_MAP(AnalysisDialog)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// AnalysisDialog message handlers


void AnalysisDialog::OnOK() 
{
	// TODO: Add extra validation here
	UpdateData(TRUE);
	m_DoPass1 = m_Pass1.GetCheck();
	m_DoPass2 = m_Pass2.GetCheck();
	m_DoPass3 = m_Pass3.GetCheck();
	m_DoWritePPMData = m_WritePPMData.GetCheck();
	m_DoWriteNormData = m_WriteNormData.GetCheck();
	m_DoWriteCountsData = m_WriteCountsData.GetCheck();
	m_DoOpenDiagnosticDialog = m_OpenDiagnosticDialog.GetCheck();

	CDialog::OnOK();
}

//m_OpenDiagnosticDialog.SetCheck(1);	
