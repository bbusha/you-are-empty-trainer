@echo off
rem ------------------------------------------------------------------
rem build trainer_overlay.dll + trainer_loader.exe (32-bit, LLVM-MinGW)
rem and copy both to the game root next to you_are_empty.exe
rem ------------------------------------------------------------------
setlocal
set OBJ=C:\Users\chris\AppData\Local\Microsoft\WinGet\Packages\MartinStorsjo.LLVM-MinGW.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\llvm-mingw-20260519-ucrt-x86_64\bin
set IMG=C:\Users\chris\AppData\Local\Temp\opencode\imgui
set HERE=%~dp0
set GAME=%HERE%..\..\..\..\..\

echo === overlay dll ===
"%OBJ%\g++.exe" -m32 -O2 -DNDEBUG -std=c++17 -shared -o "%HERE%trainer_overlay.dll" ^
  "%HERE%overlay.cpp" ^
  "%IMG%\imgui.cpp" "%IMG%\imgui_draw.cpp" "%IMG%\imgui_tables.cpp" "%IMG%\imgui_widgets.cpp" ^
  "%IMG%\backends\imgui_impl_win32.cpp" ^
  -I"%IMG%" -I"%IMG%\backends" ^
  -static ^
  -lgdi32 -luser32 -ldwmapi -lpsapi
if errorlevel 1 goto :err

echo === loader exe ===
"%OBJ%\g++.exe" -m32 -O2 -static -x c++ -o "%HERE%trainer_loader.exe" "%HERE%loader.c"
if errorlevel 1 goto :err

echo === external trainer res ===
pushd "%HERE%"
"%OBJ%\windres.exe" trainer_external.rc trainer_external.res
if errorlevel 1 goto :err
popd

echo === external trainer exe ===
"%OBJ%\gcc.exe" -m32 -O2 -static -o "%HERE%trainer_external.exe" ^
  "%HERE%trainer_external.c" "%HERE%trainer_external.res" ^
  -lgdi32 -luser32 -lpsapi
if errorlevel 1 goto :err

copy /Y "%HERE%trainer_overlay.dll" "%GAME%" >nul
copy /Y "%HERE%trainer_loader.exe" "%GAME%" >nul
copy /Y "%HERE%trainer_external.exe" "%GAME%" >nul
echo === done: trainer_external.exe + trainer_loader.exe + trainer_overlay.dll in game root ===
goto :eof

:err
echo BUILD FAILED
exit /b 1