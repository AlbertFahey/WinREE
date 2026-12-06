// winree.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "winree.h"

#include "mainfrm.h"
#include "AnalysisDialog.h"
#include "DiagnosticDialog.h"
#include "winredoc.h"
#include "winrevw.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif
       
char theFileName[512];
int PrintPlot=FALSE;
int AutoRun=FALSE;
int AutoExit=FALSE;     
/////////////////////////////////////////////////////////////////////////////
// CWinreeApp

BEGIN_MESSAGE_MAP(CWinreeApp, CWinApp)
	//{{AFX_MSG_MAP(CWinreeApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG_MAP
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
	// Standard print setup command
	ON_COMMAND(ID_FILE_PRINT_SETUP, CWinApp::OnFilePrintSetup)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CWinreeApp construction

CWinreeApp::CWinreeApp()
{
// TODO: add construction code here,
// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CWinreeApp object

CWinreeApp NEAR theApp;

/////////////////////////////////////////////////////////////////////////////
// CWinreeApp initialization

BOOL CWinreeApp::InitInstance()
{
extern char theFileName[512];
extern int PrintPlot;
extern int AutoRun;
extern int AutoExit;  
	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

	SetDialogBkColor();        // set dialog background color to gray
	LoadStdProfileSettings();  // Load standard INI file options (including MRU)    
	
	if (m_lpCmdLine[0] != '\0')
		{
		char Arg1[512], Arg2[512];
		sscanf(m_lpCmdLine,"%s %s",Arg1,Arg2);
		if(stricmp(Arg1,"-p") == NULL)
			{ PrintPlot = TRUE; AutoExit = TRUE; strcpy(theFileName,Arg2); }
		else
			{ PrintPlot = FALSE; strcpy(theFileName,Arg1); } 
		AutoRun=TRUE;
		m_lpCmdLine[0] = '\0';
		}
	else
		{ AutoRun = FALSE; }

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	AddDocTemplate(new CMultiDocTemplate(IDR_WINREETYPE,
			RUNTIME_CLASS(CWinreeDoc),
			RUNTIME_CLASS(CMDIChildWnd),        // standard MDI child frame
			RUNTIME_CLASS(CWinreeView)));

	// create main MDI Frame window
	CMainFrame* pMainFrame = new CMainFrame;
	if (!pMainFrame->LoadFrame(IDR_MAINFRAME))
		return FALSE;
	pMainFrame->ShowWindow(m_nCmdShow);
	pMainFrame->UpdateWindow();
	m_pMainWnd = pMainFrame;

	// create a new (empty) document
	OnFileNew();
 
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

// Implementation
protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//{{AFX_MSG(CAboutDlg)
		// No message handlers
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// App command to run the dialog
void CWinreeApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// CWinreeApp commands
