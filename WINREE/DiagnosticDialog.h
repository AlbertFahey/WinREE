// DiagnosticDialog.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// DiagnosticDialog dialog

class DiagnosticDialog : public CDialog
{
// Construction
public:
	DiagnosticDialog(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(DiagnosticDialog)
	enum { IDD = IDD_DiagnosticDialog };
	CListBox	m_DiagnosticList;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(DiagnosticDialog)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
	CWnd *m_pParent;
protected:

	// Generated message map functions
	//{{AFX_MSG(DiagnosticDialog)
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
