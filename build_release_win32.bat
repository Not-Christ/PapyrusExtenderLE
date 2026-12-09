@echo off
setlocal enabledelayedexpansion

set "CMAKE_EXE=C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
if not exist "%CMAKE_EXE%" (
    for /f "delims=" %%i in ('where cmake 2^>nul') do set "CMAKE_EXE=%%i"
)

if not exist "%CMAKE_EXE%" (
    echo ERROR: cmake.exe not found.
    exit /b 1
)

set "ROOT=%~dp0"
if "%ROOT:~-1%"=="\" set "ROOT=%ROOT:~0,-1%"

echo [1/4] Configuring po3-PapyrusExtender-LE (Win32)...
"%CMAKE_EXE%" -S "%ROOT%" -B "%ROOT%\build" -G "Visual Studio 17 2022" -A Win32
if %errorlevel% neq 0 exit /b %errorlevel%

echo [2/4] Building Release Win32...
"%CMAKE_EXE%" --build "%ROOT%\build" --config Release --parallel
if %errorlevel% neq 0 exit /b %errorlevel%

echo [3/4] Running unit tests...
"%ROOT%\build\Release\po3_PapyrusExtender_tests.exe"
if %errorlevel% neq 0 exit /b %errorlevel%

echo [4/4] Staging dist\SKSE\Plugins\po3_PapyrusExtender.dll...
if not exist "%ROOT%\dist\SKSE\Plugins" mkdir "%ROOT%\dist\SKSE\Plugins"
if not exist "%ROOT%\dist\Scripts\Source" mkdir "%ROOT%\dist\Scripts\Source"
copy /Y "%ROOT%\build\Release\po3_PapyrusExtender.dll" "%ROOT%\dist\SKSE\Plugins\po3_PapyrusExtender.dll" >nul
if %errorlevel% neq 0 exit /b %errorlevel%
copy /Y "%ROOT%\Papyrus\Source\scripts\*.psc" "%ROOT%\dist\Scripts\Source\" >nul

echo Build and staging succeeded: %ROOT%\dist\SKSE\Plugins\po3_PapyrusExtender.dll
exit /b 0
