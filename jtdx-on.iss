; JTDX-ON installer (Inno Setup 6). Built by .github/workflows/windows.yml:
;   ISCC /DAppVer=1.0.0 /DSrcDir=JTDX-ON-1.0.0-windows-x64 jtdx-on.iss
; Installed per user, with no administrator rights, in a folder the program can
; write to (the "Update Hamlib" button replaces a DLL beside jtdx.exe).
#ifndef AppVer
  #define AppVer "0.0.0"
#endif
#ifndef SrcDir
  #define SrcDir "stage"
#endif

[Setup]
AppId={{6E2B1D8C-4D0B-4E0E-9B1F-06D9A7C0B1E2}
AppName=JTDX-ON
AppVersion={#AppVer}
AppPublisher=ON6DP
AppPublisherURL=https://github.com/on6dp/jtdx-on
DefaultDirName={localappdata}\Programs\JTDX-ON
DefaultGroupName=JTDX-ON
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64
OutputDir=.
OutputBaseFilename=JTDX-ON-{#AppVer}-windows-x64-setup
SetupIconFile=icons\windows-icons\jtdx.ico
UninstallDisplayIcon={app}\bin\jtdx.exe
LicenseFile=COPYING
Compression=lzma2
SolidCompression=yes
WizardStyle=modern

[Languages]
Name: "french"; MessagesFile: "compiler:Languages\French.isl"
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "dutch"; MessagesFile: "compiler:Languages\Dutch.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"

[Files]
Source: "{#SrcDir}\*"; DestDir: "{app}"; Flags: recursesubdirs createallsubdirs ignoreversion

[Icons]
Name: "{group}\JTDX-ON"; Filename: "{app}\bin\jtdx.exe"; WorkingDir: "{app}\bin"
Name: "{group}\{cm:UninstallProgram,JTDX-ON}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\JTDX-ON"; Filename: "{app}\bin\jtdx.exe"; WorkingDir: "{app}\bin"; Tasks: desktopicon

[Run]
Filename: "{app}\bin\jtdx.exe"; Description: "{cm:LaunchProgram,JTDX-ON}"; Flags: nowait postinstall skipifsilent
