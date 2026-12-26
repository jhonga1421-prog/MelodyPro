@echo off
chcp 65001 >nul
cd /d "%~dp0.."
where cmake >nul 2>nul || (echo No se encontro CMake. Abre "x64 Native Tools Command Prompt for VS 2022". & pause & exit /b 1)
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 || goto :error
cmake --build build --config Release --parallel || goto :error
ctest --test-dir build -C Release --output-on-failure || goto :error
echo.
echo LISTO: build\MelodyPro_artefacts\Release\VST3\MelodyPro.vst3
pause
exit /b 0
:error
echo HUBO UN ERROR. Copia todo el texto de esta ventana.
pause
exit /b 1
