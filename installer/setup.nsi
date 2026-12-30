; Installer of the program (NSIS 3). build_installer.bat runs this script and
; defines AUTHOR_NAME, AUTHOR_FOLDER, ORGANIZATION, PROGRAM_NAME, PROGRAM_VERSION
; (all taken from author.h) and OUTPUT_FILE.

Unicode true
!include "MUI2.nsh"
!include "x64.nsh"
!include "LogicLib.nsh"

!define EXE_NAME "StudentPoints.exe"
!define UNINSTALL_KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\${ORGANIZATION}_${AUTHOR_FOLDER}"

Name "${PROGRAM_NAME}"
OutFile "${OUTPUT_FILE}"
RequestExecutionLevel admin
SetCompressor /SOLID lzma

; C:\Program Files\VVK\Name_Surname
InstallDir "$PROGRAMFILES64\${ORGANIZATION}\${AUTHOR_FOLDER}"

; Creator and organization in the file properties of the installer
VIProductVersion "${PROGRAM_VERSION}.0.0"
VIAddVersionKey "ProductName" "${PROGRAM_NAME}"
VIAddVersionKey "ProductVersion" "${PROGRAM_VERSION}"
VIAddVersionKey "FileVersion" "${PROGRAM_VERSION}"
VIAddVersionKey "FileDescription" "${PROGRAM_NAME} installer"
VIAddVersionKey "CompanyName" "${ORGANIZATION}"
VIAddVersionKey "LegalCopyright" "${AUTHOR_NAME}"

!define MUI_ICON "..\gui\app.ico"
!define MUI_ABORTWARNING
!define MUI_WELCOMEPAGE_TEXT "This will install ${PROGRAM_NAME} ${PROGRAM_VERSION} on your computer.$\r$\n$\r$\nCreator: ${AUTHOR_NAME}$\r$\nOrganization: ${ORGANIZATION}$\r$\n$\r$\nClick Next to continue."
!define MUI_FINISHPAGE_RUN
!define MUI_FINISHPAGE_RUN_FUNCTION StartProgram
!define MUI_FINISHPAGE_RUN_TEXT "Start ${PROGRAM_NAME}"

!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "English"

Function .onInit
    ${IfNot} ${RunningX64}
        MessageBox MB_ICONSTOP "This program needs 64-bit Windows." /SD IDOK
        Abort
    ${EndIf}
    SetRegView 64
    ; 461808 = .NET Framework 4.7.2
    ReadRegDWORD $0 HKLM "SOFTWARE\Microsoft\NET Framework Setup\NDP\v4\Full" "Release"
    ${If} $0 < 461808
        MessageBox MB_ICONEXCLAMATION|MB_OKCANCEL "The program needs .NET Framework 4.7.2 or newer, which was not found on this computer. It is part of Windows 10 (since version 1803) and Windows 11.$\r$\n$\r$\nInstall anyway?" /SD IDOK IDOK continue
        Abort
        continue:
    ${EndIf}
FunctionEnd

; Started through Explorer, so the program does not run as administrator
Function StartProgram
    Exec '"$WINDIR\explorer.exe" "$INSTDIR\${EXE_NAME}"'
FunctionEnd

Function un.onInit
    SetRegView 64
FunctionEnd

Section "Install"
    SetShellVarContext all
    SetOutPath "$INSTDIR"
    File "..\dist\files\*.*"
    WriteUninstaller "$INSTDIR\Uninstall.exe"

    CreateShortCut "$SMPROGRAMS\${PROGRAM_NAME}.lnk" "$INSTDIR\${EXE_NAME}"
    CreateShortCut "$DESKTOP\${PROGRAM_NAME}.lnk" "$INSTDIR\${EXE_NAME}"

    ; Entry in Settings > Apps
    WriteRegStr HKLM "${UNINSTALL_KEY}" "DisplayName" "${PROGRAM_NAME}"
    WriteRegStr HKLM "${UNINSTALL_KEY}" "DisplayVersion" "${PROGRAM_VERSION}"
    WriteRegStr HKLM "${UNINSTALL_KEY}" "Publisher" "${ORGANIZATION}"
    WriteRegStr HKLM "${UNINSTALL_KEY}" "Contact" "${AUTHOR_NAME}"
    WriteRegStr HKLM "${UNINSTALL_KEY}" "InstallLocation" "$INSTDIR"
    WriteRegStr HKLM "${UNINSTALL_KEY}" "DisplayIcon" "$INSTDIR\${EXE_NAME}"
    WriteRegStr HKLM "${UNINSTALL_KEY}" "UninstallString" '"$INSTDIR\Uninstall.exe"'
    WriteRegDWORD HKLM "${UNINSTALL_KEY}" "NoModify" 1
    WriteRegDWORD HKLM "${UNINSTALL_KEY}" "NoRepair" 1
SectionEnd

Section "Uninstall"
    SetShellVarContext all
    ; Only files that were installed: results saved by the user stay
    Delete "$INSTDIR\${EXE_NAME}"
    Delete "$INSTDIR\msvcp140*.dll"
    Delete "$INSTDIR\vcruntime140*.dll"
    Delete "$INSTDIR\Students.txt"
    Delete "$INSTDIR\Uninstall.exe"
    RMDir "$INSTDIR"
    RMDir "$PROGRAMFILES64\${ORGANIZATION}"
    Delete "$SMPROGRAMS\${PROGRAM_NAME}.lnk"
    Delete "$DESKTOP\${PROGRAM_NAME}.lnk"
    DeleteRegKey HKLM "${UNINSTALL_KEY}"
SectionEnd
