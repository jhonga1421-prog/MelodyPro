@echo off
chcp 65001 >nul
net session >nul 2>&1 || (echo Ejecuta este archivo con clic derecho, "Ejecutar como administrador". & pause & exit /b 1)
set "ORIGEN=%~dp0..\build\MelodyPro_artefacts\Release\VST3\MelodyPro.vst3"
if not exist "%ORIGEN%" (echo Primero ejecuta compilar_windows.bat & pause & exit /b 1)
xcopy "%ORIGEN%" "%CommonProgramFiles%\VST3\MelodyPro.vst3\" /E /I /Y || (echo No se pudo copiar. Cierra el DAW e intenta de nuevo. & pause & exit /b 1)
echo Instalado en %CommonProgramFiles%\VST3
pause
