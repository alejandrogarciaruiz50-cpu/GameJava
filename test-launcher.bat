@echo off
chcp 65001 > nul
setlocal enabledelayedexpansion

echo ========================================
echo    Test del Lanzador
echo ========================================
echo.

echo Presione cualquier tecla para continuar...
pause > nul

echo Seleccione una opción:
echo.
echo 1. Opción 1
echo 2. Opción 2
echo 3. Salir
echo.

set /p OPCION="Ingrese el número de opción: "

echo Has seleccionado la opción: %OPCION%
pause