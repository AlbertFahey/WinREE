// winredoc.h : interface of the CWinreeDoc class
//
/////////////////////////////////////////////////////////////////////////////

class CWinreeDoc : public CDocument
{
protected: // create from serialization only
	CWinreeDoc();
	DECLARE_DYNCREATE(CWinreeDoc)

// Attributes
public:                 
	CSize m_sizeDoc;
	int	  m_FileOpen;
	char  m_RawFile[128];
	char  m_BaseName[128];
	char  m_CountsFile[128];                      
	char  m_ppmFile[128];
	char  m_NormFile[128];
	char  m_StdFile[128];
	
	float m_ppmAbund[100];		// The data in ppm.
	float m_ppmError[100];
	int   m_N_Elements;
	
	float m_NormAbund[100];		// The normalized data.
	float m_NormError[100];
		
	char  m_ElementName[100][4];// The names of all the elements.
	
	float m_OxideFactor, m_Chi;	// Statistics on the fit.
	
	char  m_Reference[100];		// Information on the conversion to ppm.
	char  m_MineralType[100];
	float m_ppmRefAbund;
	
	char  m_SampleDesc[100];	// Information on the sample
	char  m_Date[100];
	
	int   m_theMass[100];
	double m_theIndChi[100];
	int   m_theNChi;

	int	  m_DoPass1;
	int	  m_DoPass2;
	int	  m_DoPass3;

	int   m_WriteCountsData;
	int   m_WritePPMData;
	int   m_WriteNormData;

	int   m_ShowDiagnostics;

	char  m_StartupDataDir[256];

	DiagnosticDialog *m_pDiag;	// Pointer to the Diagnostic output

	CString m_RunMessage;		// Buffer to hold diagnostics

// Operations
public:
	void CWinreeDoc::AnalyzeData(void);
	void CWinreeDoc::ShowDiag(char *s);

// Implementation
public:
	virtual ~CWinreeDoc();
	virtual void Serialize(CArchive& ar);	// overridden for document i/o
#ifdef _DEBUG
	virtual	void AssertValid() const;
	virtual	void Dump(CDumpContext& dc) const;
#endif
protected:
	void	InitDocument();
	virtual	BOOL	OnNewDocument();

// Generated message map functions
protected:
	//{{AFX_MSG(CWinreeDoc)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
