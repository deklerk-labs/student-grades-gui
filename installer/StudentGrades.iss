; Inno Setup 6, 64-bit Windows. The author comes from installer/creator.txt.
#ifndef CreatorName
  #error "Build with scripts/build-installer.ps1 and provide the real creator name."
#endif
#ifndef CreatorFolder
  #error "CreatorFolder is required."
#endif

[Setup]
AppId={{4694BD5F-96A7-452A-9C3F-2AB7F22C6E89}
AppName=Student Grades GUI
AppVersion=1.0
AppPublisher=VVK
AppCopyright=Copyright (C) {#CreatorName}
VersionInfoCompany=VVK
VersionInfoDescription=Student Grades GUI Installer
VersionInfoProductName=Student Grades GUI
VersionInfoCopyright=Copyright (C) {#CreatorName}
DefaultDirName={autopf}\VVK\{#CreatorFolder}
DefaultGroupName=VVK\Student Grades GUI
DisableProgramGroupPage=yes
PrivilegesRequired=admin
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
UninstallDisplayIcon={app}\StudentGradesGui.exe
OutputDir=..\dist
OutputBaseFilename=StudentGradesSetup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
SetupLogging=yes

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Files]
Source: "..\build\Release\StudentGradesGui.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\Students.txt"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\README.md"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build\Release\creator.txt"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build\Release\vc_redist.x64.exe"; DestDir: "{tmp}"; Flags: deleteafterinstall

[Icons]
Name: "{group}\Student Grades GUI"; Filename: "{app}\StudentGradesGui.exe"; WorkingDir: "{app}"
Name: "{autodesktop}\Student Grades GUI"; Filename: "{app}\StudentGradesGui.exe"; WorkingDir: "{app}"; Tasks: desktopicon
Name: "{group}\Uninstall Student Grades GUI"; Filename: "{uninstallexe}"

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"; GroupDescription: "Additional shortcuts"; Flags: unchecked

[Run]
Filename: "{tmp}\vc_redist.x64.exe"; Parameters: "/install /quiet /norestart"; StatusMsg: "Installing Microsoft Visual C++ runtime..."; Flags: waituntilterminated
Filename: "{app}\StudentGradesGui.exe"; Description: "Launch Student Grades GUI"; Flags: nowait postinstall skipifsilent

[Code]
function InitializeSetup(): Boolean;
var
  ReleaseValue: Cardinal;
begin
  Result := RegQueryDWordValue(HKLM64,
    'SOFTWARE\Microsoft\NET Framework Setup\NDP\v4\Full', 'Release', ReleaseValue)
    and (ReleaseValue >= 528040);
  if not Result then
    MsgBox('This application requires Microsoft .NET Framework 4.8 or later. Install it from Microsoft and run this installer again.',
      mbError, MB_OK);
end;
