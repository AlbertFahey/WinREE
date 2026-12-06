// DiagnosticDialog.cpp : implementation file
//

#include "stdafx.h"
#include "winree.h"
#include "DiagnosticDialog.h"
#include "winredoc.h"
#include "winrevw.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// DiagnosticDialog dialog


DiagnosticDialog::DiagnosticDialog(CWnd* pParent /*=NULL*/)
	: CDialog(DiagnosticDialog::IDD, pParent)
{
	//{{AFX_DATA_INIT(DiagnosticDialog)
	//}}AFX_DATA_INIT
	ASSERT(m_pParent != NULL);
	m_pParent = pParent;
}


void DiagnosticDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(DiagnosticDialog)
	DDX_Control(pDX, IDC_Diagnostics, m_DiagnosticList);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(DiagnosticDialog, CDialog)
	//{{AFX_MSG_MAP(DiagnosticDialog)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// DiagnosticDialog message handlers

void DiagnosticDialog::OnCancel() 
{
((CWinreeView *)m_pParent)->DiagnosticsDone();
DestroyWindow();	
//	CDialog::OnCancel();
}

void DiagnosticDialog::PostNcDestroy() 
{

delete this;

//CDialog::PostNcDestroy();
}
