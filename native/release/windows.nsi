; The Windows installer, made by tools/release.py: makensis -DVERSION=1.2.3 -DFILES=folder -DOUT=file windows.nsi
; It installs for one player, without administrator rights. The updater can run it with /S, and /RESTART to start HERZ afterwards.
Unicode True
SetCompressor /SOLID lzma
!include MUI2.nsh
!include LogicLib.nsh
!include FileFunc.nsh
!include WinVer.nsh
!include x64.nsh

Name "HERZ"
BrandingText "HERZ ${VERSION}"
OutFile "${OUT}"
RequestExecutionLevel user
InstallDir "$LOCALAPPDATA\Programs\HERZ"
InstallDirRegKey HKCU "Software\HERZ" "Folder"
ManifestDPIAware true
VIProductVersion "${VERSION}.0"
VIAddVersionKey "ProductName" "HERZ"
VIAddVersionKey "FileDescription" "HERZ Setup"
VIAddVersionKey "FileVersion" "${VERSION}"
VIAddVersionKey "ProductVersion" "${VERSION}"
VIAddVersionKey "LegalCopyright" "MIT licence, sandrscore"

!define ENTRY "Software\Microsoft\Windows\CurrentVersion\Uninstall\HERZ"
!define MUI_ICON "..\desktop\icon\herz.ico"
!define MUI_UNICON "..\desktop\icon\herz.ico"
!define MUI_ABORTWARNING
!define MUI_WELCOMEFINISHPAGE_BITMAP "..\desktop\icon\side.bmp"
!define MUI_COMPONENTSPAGE_NODESC
!define MUI_FINISHPAGE_RUN "$INSTDIR\herz.exe"
!define MUI_FINISHPAGE_TEXT "$(FinishText)"
!define MUI_UNCONFIRMPAGE_TEXT_TOP "$(KeepText)"
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "English"
!insertmacro MUI_LANGUAGE "Japanese"

LangString FinishText ${LANG_ENGLISH} "HERZ is installed. At the first start it asks for the disc image of your copy of Shin Seiki Evangelion 2."
LangString FinishText ${LANG_JAPANESE} "HERZのインストールが完了しました。最初の起動時に、お持ちの「新世紀エヴァンゲリオン２」のディスクイメージを選択してください。"
LangString KeepText ${LANG_ENGLISH} "This removes HERZ. Your saves, settings and mods stay in $APPDATA\herz."
LangString KeepText ${LANG_JAPANESE} "HERZを削除します。セーブデータ、設定、MODは $APPDATA\herz に残ります。"
LangString Running ${LANG_ENGLISH} "HERZ is still running. Close it, then try again."
LangString Running ${LANG_JAPANESE} "HERZが起動しています。終了してから再試行してください。"
LangString System ${LANG_ENGLISH} "HERZ needs 64-bit Windows 10 or later."
LangString System ${LANG_JAPANESE} "HERZには64ビット版のWindows 10以降が必要です。"
LangString Program ${LANG_ENGLISH} "HERZ"
LangString Program ${LANG_JAPANESE} "HERZ"
LangString Desktop ${LANG_ENGLISH} "Desktop shortcut"
LangString Desktop ${LANG_JAPANESE} "デスクトップのショートカット"

; A program that runs cannot be written to. A silent installer waits up to 30 seconds.
!macro WAIT_FOR_EXIT
    StrCpy $1 0
    ${Do}
        ${IfNot} ${FileExists} "$INSTDIR\herz.exe"
            ${ExitDo}
        ${EndIf}
        ClearErrors
        FileOpen $0 "$INSTDIR\herz.exe" a
        ${IfNot} ${Errors}
            FileClose $0
            ${ExitDo}
        ${EndIf}
        ${If} ${Silent}
            IntOp $1 $1 + 1
            ${If} $1 > 60
                SetErrorLevel 2
                Quit
            ${EndIf}
            Sleep 500
        ${Else}
            MessageBox MB_RETRYCANCEL|MB_ICONEXCLAMATION "$(Running)" IDRETRY +2
            Abort
        ${EndIf}
    ${Loop}
    ClearErrors
!macroend

Function .onInit
    ${IfNot} ${RunningX64}
    ${OrIfNot} ${AtLeastWin10}
        MessageBox MB_OK|MB_ICONSTOP "$(System)" /SD IDOK
        SetErrorLevel 3
        Quit
    ${EndIf}
FunctionEnd

; The updater asks for this when the player wants to go on at once. If it failed, the old one is still there.
Function start_again
    ${GetParameters} $0
    ClearErrors
    ${GetOptions} $0 "/RESTART" $1
    ${IfNot} ${Errors}
    ${AndIf} ${FileExists} "$INSTDIR\herz.exe"
        Exec '"$INSTDIR\herz.exe"'
    ${EndIf}
FunctionEnd

Function .onInstSuccess
    Call start_again
FunctionEnd

Function .onInstFailed
    Call start_again
FunctionEnd

Section "$(Program)" Main
    SectionIn RO
    !insertmacro WAIT_FOR_EXIT
    SetOutPath "$INSTDIR"
    File "${FILES}\herz.exe"
    File "${FILES}\SDL3.dll"
    SetOutPath "$INSTDIR\licenses"
    File "${FILES}\licenses\*.txt"
    SetOutPath "$INSTDIR"
    WriteUninstaller "$INSTDIR\uninstall.exe"
    CreateShortcut "$SMPROGRAMS\HERZ.lnk" "$INSTDIR\herz.exe"
    WriteRegStr HKCU "Software\HERZ" "Folder" "$INSTDIR"
    WriteRegStr HKCU "${ENTRY}" "DisplayName" "HERZ"
    WriteRegStr HKCU "${ENTRY}" "DisplayVersion" "${VERSION}"
    WriteRegStr HKCU "${ENTRY}" "DisplayIcon" "$INSTDIR\herz.exe"
    WriteRegStr HKCU "${ENTRY}" "Publisher" "sandrscore"
    WriteRegStr HKCU "${ENTRY}" "URLInfoAbout" "https://github.com/sandrscore/herz-eva2"
    WriteRegStr HKCU "${ENTRY}" "InstallLocation" "$INSTDIR"
    WriteRegStr HKCU "${ENTRY}" "UninstallString" '"$INSTDIR\uninstall.exe"'
    WriteRegStr HKCU "${ENTRY}" "QuietUninstallString" '"$INSTDIR\uninstall.exe" /S'
    WriteRegDWORD HKCU "${ENTRY}" "NoModify" 1
    WriteRegDWORD HKCU "${ENTRY}" "NoRepair" 1
    SectionGetSize ${Main} $0
    WriteRegDWORD HKCU "${ENTRY}" "EstimatedSize" $0
SectionEnd

Section /o "$(Desktop)" OnDesktop
    CreateShortcut "$DESKTOP\HERZ.lnk" "$INSTDIR\herz.exe"
SectionEnd

; Only what the installer made, by name. The folder goes only if nothing else is in it.
Section "Uninstall"
    !insertmacro WAIT_FOR_EXIT
    Delete "$INSTDIR\herz.exe"
    Delete "$INSTDIR\SDL3.dll"
    Delete "$INSTDIR\licenses\HERZ.txt"
    Delete "$INSTDIR\licenses\SDL3.txt"
    Delete "$INSTDIR\licenses\fdlibm.txt"
    Delete "$INSTDIR\licenses\fonts.txt"
    Delete "$INSTDIR\licenses\llvm-mingw.txt"
    Delete "$INSTDIR\licenses\miniz.txt"
    RMDir "$INSTDIR\licenses"
    Delete "$INSTDIR\uninstall.exe"
    RMDir "$INSTDIR"
    Delete "$SMPROGRAMS\HERZ.lnk"
    Delete "$DESKTOP\HERZ.lnk"
    DeleteRegKey HKCU "${ENTRY}"
    DeleteRegKey HKCU "Software\HERZ"
SectionEnd
