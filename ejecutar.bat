@echo off
setlocal

set "MINGW_BIN=C:\msys64\ucrt64\bin"

if not exist "%MINGW_BIN%\gcc.exe" goto gcc_no_encontrado

set "PATH=%MINGW_BIN%;%PATH%"
pushd "%~dp0"

"%MINGW_BIN%\gcc.exe" -Wall -Wextra -std=c11 main.c funciones.c archivos.c personas.c empresas.c entidades.c departamentos.c municipios.c donaciones.c entregas.c informes.c usuarios.c -o main.exe
if errorlevel 1 goto compilacion_fallida

main.exe
set "CODIGO_SALIDA=%ERRORLEVEL%"
popd
pause
exit /b %CODIGO_SALIDA%

:compilacion_fallida
echo.
echo No se pudo compilar el proyecto.
popd
pause
exit /b 1

:gcc_no_encontrado
echo No se encontro GCC en "%MINGW_BIN%".
echo Verifica que MSYS2 este instalado en C:\msys64.
pause
exit /b 1
