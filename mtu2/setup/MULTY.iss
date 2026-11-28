[Setup]
AppName=MULTY(Demo) 
#define BuildDebug false
#define BuildFolder "build_release"

#define MySrcDir "C:\Projects\MTU2\"
#define QtDistribDir "C:\Qt\Qt5.3.2\5.3\msvc2013\bin\"

#if BuildDebug == false

#define MSDistribDir "C:\Program Files (x86)\Microsoft Visual Studio 12.0\VC\redist\x86\Microsoft.VC120.CRT\"
#define Bld "release" 

#else

#define MSDistribDir "c:\Program Files (x86)\Microsoft Visual Studio 11.0\VC\redist\x86\Microsoft.VC110.CRT\"
#define Bld "debug" 

#endif

[Setup]
AppVersion=1.0
AppPublisher=MULTY(Demo)
AppPublisherURL=
AppSupportURL=
AppUpdatesURL=
DefaultDirName={pf}\MULTY
DefaultGroupName=MULTY
OutputBaseFilename=MULTY_Demo_setup
Compression=lzma/normal


[Languages]
Name: russian; MessagesFile: compiler:Languages\Russian.isl

[Dirs]


[Tasks]


[Files]
;Source: {#MySrcDir}{#BuildFolder}\{#Bld}\MULTY.exe; DestDir: {app}
Source: {#MySrcDir}{#BuildFolder}\{#Bld}\*.*; DestDir: {app}
Source: {#MySrcDir}{#BuildFolder}\{#Bld}\accessible\*.*; DestDir: {app}\accessible
Source: {#MySrcDir}{#BuildFolder}\{#Bld}\iconengines\*.*; DestDir: {app}\iconengines
Source: {#MySrcDir}{#BuildFolder}\{#Bld}\imageformats\*.*; DestDir: {app}\imageformats
Source: {#MySrcDir}{#BuildFolder}\{#Bld}\platforms\*.*; DestDir: {app}\platforms
;Source: {#MySrcDir}\help.html; DestDir: {app}
;Source: {#MySrcDir}\help.files\*.*; DestDir: {app}\help.files\
Source: {#MSDistribDir}*.*; DestDir: {app}
;#if BuildDebug == true
;Source: {#QtDistribDir}Qt5Cored.dll; DestDir: {app}
;Source: {#QtDistribDir}Qt5Guid.dll; DestDir: {app}
;Source: {#QtDistribDir}Qt5Widgetsd.dll; DestDir: {app}
;Source: {#QtDistribDir}Qt5Xmld.dll; DestDir: {app}
;Source: {#QtDistribDir}Qt5Xmld.dll; DestDir: {app}
;Source: {#QtDistribDir}icuin52.dll; DestDir: {app}
;Source: {#QtDistribDir}ICUDT52.DLL; DestDir: {app}
;Source: {#QtDistribDir}libGLESv2.dll; DestDir: {app}
;Source: {#QtDistribDir}..\plugins\platforms\qwindowsd.dll; DestDir: {app}\platforms
;Source: {#QtDistribDir}..\plugins\platforms\qminimald.dll; DestDir: {app}\platforms
;Source: {#QtDistribDir}..\plugins\platforms\qoffscreend.dll; DestDir: {app}\platforms
;#else
;Source: {#QtDistribDir}Qt5Core.dll; DestDir: {app}
;Source: {#QtDistribDir}Qt5Gui.dll; DestDir: {app}
;Source: {#QtDistribDir}Qt5Widgets.dll; DestDir: {app}
;Source: {#QtDistribDir}Qt5Xml.dll; DestDir: {app}
;Source: {#QtDistribDir}icuin52.dll; DestDir: {app}
;Source: {#QtDistribDir}ICUDT52.DLL; DestDir: {app}
;Source: {#QtDistribDir}ICUUC52.DLL; DestDir: {app}
;Source: {#QtDistribDir}..\plugins\platforms\qwindows.dll; DestDir: {app}\platforms
;Source: {#QtDistribDir}..\plugins\platforms\qminimal.dll; DestDir: {app}\platforms
;Source: {#QtDistribDir}..\plugins\platforms\qoffscreen.dll; DestDir: {app}\platforms
;#endif

[Icons]
Name: {group}\MULTY(Demo) ; Filename: {app}\MULTY.exe; WorkingDir: {app}

[Run]