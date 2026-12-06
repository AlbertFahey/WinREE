; CLW file contains information for the MFC ClassWizard

[General Info]
Version=1
LastClass=AnalysisDialog
LastTemplate=CDialog
NewFileInclude1=#include "stdafx.h"
NewFileInclude2=#include "winree.h"
VbxHeaderFile=winree.h
VbxImplementationFile=winree.cpp

ClassCount=7
Class1=CWinreeApp
Class2=CWinreeDoc
Class3=CWinreeView
Class4=CMainFrame
Class5=CAboutDlg

ResourceCount=5
Resource1=IDD_ABOUTBOX
Resource2=IDR_MAINFRAME
LastPage=0
Resource3=IDR_WINREETYPE
Class6=AnalysisDialog
Resource4=IDD_DiagnosticDialog
Class7=DiagnosticDialog
Resource5=IDD_AnalysisOptions

[CLS:CWinreeApp]
Type=0
HeaderFile=winree.h
ImplementationFile=winree.cpp
Filter=N
LastObject=CWinreeApp

[CLS:CWinreeDoc]
Type=0
HeaderFile=winredoc.h
ImplementationFile=winredoc.cpp
Filter=N
LastObject=ID_FILE_NEW
BaseClass=CDocument
VirtualFilter=DC

[CLS:CWinreeView]
Type=0
HeaderFile=winrevw.h
ImplementationFile=winrevw.cpp
Filter=C
LastObject=CWinreeView
BaseClass=CScrollView
VirtualFilter=VWC

[CLS:CMainFrame]
Type=0
HeaderFile=mainfrm.h
ImplementationFile=mainfrm.cpp
Filter=T
LastObject=CMainFrame

[CLS:CAboutDlg]
Type=0
HeaderFile=winree.cpp
ImplementationFile=winree.cpp
Filter=D

[DLG:IDD_ABOUTBOX]
Type=1
Class=CAboutDlg
ControlCount=8
Control1=IDC_STATIC,static,1342177283
Control2=IDC_STATIC,static,1342308353
Control3=IDC_STATIC,static,1342308352
Control4=IDOK,button,1342373889
Control5=IDC_STATIC,static,1342308353
Control6=IDC_STATIC,static,1342308352
Control7=IDC_STATIC,static,1342308352
Control8=IDC_STATIC,static,1342308352

[MNU:IDR_MAINFRAME]
Type=1
Class=CMainFrame
Command1=ID_FILE_OPEN
Command2=ID_FILE_PRINT_SETUP
Command3=ID_FILE_MRU_FILE1
Command4=ID_APP_EXIT
Command5=ID_VIEW_TOOLBAR
Command6=ID_VIEW_STATUS_BAR
Command7=ID_APP_ABOUT
CommandCount=7

[MNU:IDR_WINREETYPE]
Type=1
Class=CWinreeView
Command1=ID_FILE_OPEN
Command2=ID_FILE_CLOSE
Command3=ID_FILE_PRINT
Command4=ID_FILE_PRINT_PREVIEW
Command5=ID_FILE_PRINT_SETUP
Command6=ID_FILE_MRU_FILE1
Command7=ID_APP_EXIT
Command8=ID_CopyChi
Command9=ID_EDIT_ANALYSISOPTIONS
Command10=ID_VIEW_TOOLBAR
Command11=ID_VIEW_STATUS_BAR
Command12=ID_WINDOW_NEW
Command13=ID_WINDOW_CASCADE
Command14=ID_WINDOW_TILE_HORZ
Command15=ID_WINDOW_ARRANGE
Command16=ID_APP_ABOUT
CommandCount=16

[ACL:IDR_MAINFRAME]
Type=1
Class=CWinreeView
Command1=ID_EDIT_COPY
Command2=ID_FILE_PRINT
Command3=ID_FILE_NEW
Command4=ID_EDIT_PASTE
Command5=ID_EDIT_UNDO
Command6=ID_EDIT_CUT
Command7=ID_NEXT_PANE
Command8=ID_PREV_PANE
Command9=ID_EDIT_COPY
Command10=ID_EDIT_PASTE
Command11=ID_EDIT_CUT
Command12=ID_EDIT_UNDO
CommandCount=12

[DLG:IDD_AnalysisOptions]
Type=1
Class=AnalysisDialog
ControlCount=17
Control1=IDOK,button,1342242817
Control2=IDCANCEL,button,1342242816
Control3=IDC_DoPass1,button,1342242819
Control4=IDC_DoPass2,button,1342242819
Control5=IDC_DoPass3,button,1342242819
Control6=IDC_STATIC,button,1342177287
Control7=IDC_NormFile,edit,1350631552
Control8=IDC_NormBrowse,button,1342242816
Control9=IDC_STATIC,static,1342308352
Control10=IDC_STATIC,static,1342308352
Control11=IDC_StartupDataDir,edit,1350631552
Control12=IDC_StartupDirBrowse,button,1342242816
Control13=IDC_WritePPMData,button,1342242819
Control14=IDC_WriteCountsData,button,1342242819
Control15=IDC_WriteNormData,button,1342242819
Control16=IDC_STATIC,button,1342177287
Control17=IDC_OpenDiagnosticsDialog,button,1342242819

[CLS:AnalysisDialog]
Type=0
HeaderFile=AnalysisDialog.h
ImplementationFile=AnalysisDialog.cpp
BaseClass=CDialog
Filter=D
LastObject=IDOK
VirtualFilter=dWC

[DLG:IDD_DiagnosticDialog]
Type=1
Class=DiagnosticDialog
ControlCount=2
Control1=IDCANCEL,button,1342242816
Control2=IDC_Diagnostics,listbox,1353777411

[CLS:DiagnosticDialog]
Type=0
HeaderFile=DiagnosticDialog.h
ImplementationFile=DiagnosticDialog.cpp
BaseClass=CDialog
Filter=D
LastObject=IDC_DiagnosticDisplay
VirtualFilter=dWC

