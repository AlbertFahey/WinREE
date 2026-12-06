# Microsoft Developer Studio Project File - Name="winree" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=winree - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "winree.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "winree.mak" CFG="winree - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "winree - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "winree - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "winree - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir ".\Release"
# PROP BASE Intermediate_Dir ".\Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 2
# PROP Use_Debug_Libraries 0
# PROP Output_Dir ".\Release"
# PROP Intermediate_Dir ".\Release"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /c
# ADD CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /FR /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 /nologo /subsystem:windows /machine:I386 /nodefaultlib:"libc libcmt"

!ELSEIF  "$(CFG)" == "winree - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir ".\Debug"
# PROP BASE Intermediate_Dir ".\Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir ".\Debug"
# PROP Intermediate_Dir ".\Debug"
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /c
# ADD CPP /nologo /MT /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /FR /YX /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libc libcmt"

!ENDIF 

# Begin Target

# Name "winree - Win32 Release"
# Name "winree - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat;for;f90"
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\ree_abun.src\abunmain.cpp
# End Source File
# Begin Source File

SOURCE=.\AnalysisDialog.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\ree_abun.src\conc_ree.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\deconv.src\dcnv_1.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\deconv.src\dcnv_2.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\deconv.src\dcnv_3.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\ree_abun.src\dcnv_tra.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\deconv.src\dcnvmain.cpp
# End Source File
# Begin Source File

SOURCE=.\DiagnosticDialog.cpp
# End Source File
# Begin Source File

SOURCE=.\drawree.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\norm.src\getchond.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\ree_abun.src\getcntsd.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\deconv.src\getline.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\deconv.src\getoxide.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\norm.src\getppmd.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\deconv.src\getrawd.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\ree_abun.src\instring.cpp
# End Source File
# Begin Source File

SOURCE=.\mainfrm.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\deconv.src\matinv.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\norm.src\normmain.cpp
# End Source File
# Begin Source File

SOURCE=\users\ajf\SRC\WindowsSource\ree_abun.src\select_d.cpp
# End Source File
# Begin Source File

SOURCE=.\stdafx.cpp
# End Source File
# Begin Source File

SOURCE=.\tableree.cpp
# End Source File
# Begin Source File

SOURCE=.\winredoc.cpp
# End Source File
# Begin Source File

SOURCE=.\winree.cpp
# End Source File
# Begin Source File

SOURCE=.\winree.rc
# End Source File
# Begin Source File

SOURCE=.\winrevw.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl;fi;fd"
# Begin Source File

SOURCE=.\AnalysisDialog.h
# End Source File
# Begin Source File

SOURCE=.\DiagnosticDialog.h
# End Source File
# Begin Source File

SOURCE=.\mainfrm.h
# End Source File
# Begin Source File

SOURCE=.\reegraph.h
# End Source File
# Begin Source File

SOURCE=.\resource.h
# End Source File
# Begin Source File

SOURCE=.\stdafx.h
# End Source File
# Begin Source File

SOURCE=.\tableree.h
# End Source File
# Begin Source File

SOURCE=.\winredoc.h
# End Source File
# Begin Source File

SOURCE=.\winree.h
# End Source File
# Begin Source File

SOURCE=.\winrevw.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;cnt;rtf;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\RES\TOOLBAR.BMP
# End Source File
# Begin Source File

SOURCE=.\RES\WINREDOC.ICO
# End Source File
# Begin Source File

SOURCE=.\RES\WINREE.ICO
# End Source File
# Begin Source File

SOURCE=.\res\winree.rc2
# End Source File
# End Group
# End Target
# End Project
