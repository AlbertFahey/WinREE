// winrevw.h : interface of the CWinreeView class
//
/////////////////////////////////////////////////////////////////////////////

class CWinreeView : public CScrollView
{
protected: // create from serialization only
	CWinreeView();
	DECLARE_DYNCREATE(CWinreeView)

// Attributes
public:
	CWinreeDoc* GetDocument();

// Operations
public:
	void DiagnosticsDone();

// Implementation
public:                           
	void	OnInitialUpdate();
	virtual ~CWinreeView();
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Printing support
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Generated message map functions
protected:
	//{{AFX_MSG(CWinreeView)
	afx_msg void OnCopyChi();
	afx_msg void OnEditAnalysisoptions();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG	// debug version in winrevw.cpp
inline CWinreeDoc* CWinreeView::GetDocument()
   { return (CWinreeDoc*) m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////
