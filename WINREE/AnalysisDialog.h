// AnalysisDialog.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// AnalysisDialog dialog

class AnalysisDialog : public CDialog
{
// Construction
public:
	AnalysisDialog(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(AnalysisDialog)
	enum { IDD = IDD_AnalysisOptions };
	CButton	m_WritePPMData;
	CButton	m_WriteNormData;
	CButton	m_WriteCountsData;
	CButton	m_OpenDiagnosticDialog;
	CButton	m_Pass3;
	CButton	m_Pass2;
	CButton	m_Pass1;
	CString	m_NormFileName;
	CString	m_StartupDataDir;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(AnalysisDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
	int m_DoPass1;
	int m_DoPass2;
	int m_DoPass3;
	int m_DoWritePPMData;
	int m_DoWriteNormData;
	int m_DoWriteCountsData;
	int m_DoOpenDiagnosticDialog;

protected:

	// Generated message map functions
	//{{AFX_MSG(AnalysisDialog)
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
