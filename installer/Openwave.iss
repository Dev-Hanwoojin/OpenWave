#define MyAppName "Openwave"
#define MyAppVersion "0.3.0"
#define MyAppPublisher "WooJin Han"
#define MyAppURL "https://github.com/Dev-Hanwoojin/OpenWave"

[Setup]
AppId={{B36F5C1E-6B8E-4C1E-9E3A-3F2C4D9A9B10}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
DisableProgramGroupPage=yes
OutputDir=..\installer\output
OutputBaseFilename=Openwave-{#MyAppVersion}-Setup
Compression=lzma
SolidCompression=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
WizardStyle=modern

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "Create a &desktop shortcut for the Standalone app"; GroupDescription: "Additional shortcuts:"; Flags: unchecked

[Files]
Source: "..\build\Openwave_artefacts\Release\Standalone\Openwave.exe"; DestDir: "{autopf}\{#MyAppName}"; Flags: ignoreversion
Source: "..\build\Openwave_artefacts\Release\VST3\Openwave.vst3\*"; DestDir: "{commoncf64}\VST3\Openwave.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "..\README.md"; DestDir: "{autopf}\{#MyAppName}"; Flags: ignoreversion
Source: "..\LICENSE"; DestDir: "{autopf}\{#MyAppName}"; Flags: ignoreversion

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{autopf}\{#MyAppName}\Openwave.exe"
Name: "{group}\Uninstall {#MyAppName}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#MyAppName}"; Filename: "{autopf}\{#MyAppName}\Openwave.exe"; Tasks: desktopicon

[Run]
Filename: "{autopf}\{#MyAppName}\Openwave.exe"; Description: "Launch {#MyAppName} now"; Flags: nowait postinstall skipifsilent unchecked
