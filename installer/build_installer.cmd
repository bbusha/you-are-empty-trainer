@echo off
rem builds YouAreEmptyTrainerSetup.exe (self-contained installer)
setlocal
set MINGW=C:\Users\chris\AppData\Local\Microsoft\WinGet\Packages\MartinStorsjo.LLVM-MinGW.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\llvm-mingw-20260519-ucrt-x86_64\bin
set HERE=%~dp0
cd /d "%HERE%"

"%MINGW%\windres.exe" setup.rc setup.res || goto :err
"%MINGW%\gcc.exe" -m32 -O2 -o YouAreEmptyTrainerSetup.exe setup.c setup.res -lshell32 -lole32 || goto :err
copy /Y YouAreEmptyTrainerSetup.exe "..\..\..\..\YouAreEmptyTrainerSetup.exe" >nul 2>&1
echo === done: YouAreEmptyTrainerSetup.exe (installer dir + game root) ===
goto :eof
:err
echo === build FAILED ===
exit /b 1