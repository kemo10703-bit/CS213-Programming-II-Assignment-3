@echo off
setlocal
cd /d "%~dp0"
where cl >nul 2>nul
if %errorlevel%==0 goto build
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto nocl
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSPATH=%%i"
if not defined VSPATH goto nocl
call "%VSPATH%\VC\Auxiliary\Build\vcvars64.bat" >nul

:build
if not exist build mkdir build
echo Building the GUI, please wait...
cl /nologo /EHsc /std:c++17 /utf-8 /O2 /Fo:build\ /Fe:BoardGamesGUI.exe gui\gui_main.cpp XO_Game.cpp MemoryXO_Game.cpp Numerical_Board.cpp MisereTicTacToe.cpp DiamondTicTacToe.cpp SUS_GAME.cpp FourInARow.cpp TicTacToe4x4.cpp TicTacToe4x4UI.cpp SmartAI4x4.cpp PyramidTicTacToe.cpp PyramidUI.cpp SmartAIPyramid.cpp game_3.cpp.cpp game_4.cpp.cpp user32.lib gdi32.lib
if errorlevel 1 goto fail
start "" BoardGamesGUI.exe
exit /b 0

:nocl
echo Visual C++ compiler not found. Install "Desktop development with C++" from Visual Studio Installer.
pause
exit /b 1

:fail
echo Build failed. Send the first error above.
pause
exit /b 1
