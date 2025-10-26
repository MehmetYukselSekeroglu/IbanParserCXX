; IbanParserCXX Setup Script
; Generated for Qt 6.9.3 MSVC2022 64-bit Application

#define MyAppName "IbanParserCXX"
#define MyAppVersion "1.0"
#define MyAppPublisher "Mehmet Yüksel Şekeroğlu"
#define MyAppURL "https://github.com/MehmetYukselSekeroglu/IbanParserCXX"
#define MyAppExeName "IbanParserCXX.exe"
#define MyAppIcon "app_icon.ico"

[Setup]
; UNIQUE APP ID - Fixed format with double braces
AppId={{9f2af1a8-e005-433d-9899-cdab19472dd8}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppVerName={#MyAppName} {#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppURL}
AppUpdatesURL={#MyAppURL}
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
AllowNoIcons=yes
; Uncomment the following line to run in non administrative install mode (install for current user only.)
; PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog
OutputDir=Output
OutputBaseFilename=IbanParserCXX_Setup
SetupIconFile=app_icon.ico
Compression=lzma
SolidCompression=yes
WizardStyle=modern
UninstallDisplayIcon={app}\{#MyAppExeName}

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "turkish"; MessagesFile: "compiler:Languages\Turkish.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
; Main application executable
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\IbanParserCXX.exe"; DestDir: "{app}"; Flags: ignoreversion

; Application icon
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\app_icon.ico"; DestDir: "{app}"; Flags: ignoreversion

; Qt Core Libraries
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\Qt6Core.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\Qt6Gui.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\Qt6Widgets.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\Qt6Network.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\Qt6Svg.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\Qt6Pdf.dll"; DestDir: "{app}"; Flags: ignoreversion

; System Libraries
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\D3Dcompiler_47.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\opengl32sw.dll"; DestDir: "{app}"; Flags: ignoreversion

; Qt Plugins - Platforms
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\platforms\*"; DestDir: "{app}\platforms"; Flags: ignoreversion recursesubdirs createallsubdirs

; Qt Plugins - Image Formats
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\imageformats\*"; DestDir: "{app}\imageformats"; Flags: ignoreversion recursesubdirs createallsubdirs

; Qt Plugins - Styles
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\styles\*"; DestDir: "{app}\styles"; Flags: ignoreversion recursesubdirs createallsubdirs

; Qt Plugins - Icon Engines
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\iconengines\*"; DestDir: "{app}\iconengines"; Flags: ignoreversion recursesubdirs createallsubdirs

; Qt Plugins - Network Information
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\networkinformation\*"; DestDir: "{app}\networkinformation"; Flags: ignoreversion recursesubdirs createallsubdirs

; Qt Plugins - TLS
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\tls\*"; DestDir: "{app}\tls"; Flags: ignoreversion recursesubdirs createallsubdirs

; Qt Plugins - Generic
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\generic\*"; DestDir: "{app}\generic"; Flags: ignoreversion recursesubdirs createallsubdirs

; Translations
Source: "D:\QTPRojects\IbanParserCXX\build\Desktop_Qt_6_9_3_MSVC2022_64bit-Release\translations\*"; DestDir: "{app}\translations"; Flags: ignoreversion recursesubdirs createallsubdirs

; Visual C++ Redistributable (Download from https://aka.ms/vs/17/release/vc_redist.x64.exe)
; Source: "vcredist_x64.exe"; DestDir: "{tmp}"; Flags: deleteafterinstall

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; IconFilename: "{app}\{#MyAppIcon}"
Name: "{group}\{cm:UninstallProgram,{#MyAppName}}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; IconFilename: "{app}\{#MyAppIcon}"; Tasks: desktopicon

[Run]
; Uncomment the following lines if including VC++ redistributable
; Filename: "{tmp}\vcredist_x64.exe"; Parameters: "/install /quiet /norestart"; StatusMsg: "Installing VC++ Redistributable..."; Check: VCRedistNeedsInstall

Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram,{#StringChange(MyAppName, '&', '&&')}}"; Flags: nowait postinstall skipifsilent

[Code]
// Function to check if VC++ Redistributable is needed
function VCRedistNeedsInstall: Boolean;
var 
  Version: String;
begin
  if RegQueryStringValue(HKEY_LOCAL_MACHINE, 'SOFTWARE\Microsoft\VisualStudio\14.0\VC\Runtimes\x64', 'Version', Version) then
  begin
    Result := (CompareStr(Version, 'v14.30.30704.0') < 0);
  end
  else 
  begin
    Result := True;
  end;
end;