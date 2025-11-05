@echo off
chcp 65001 > nul
setlocal enabledelayedexpansion

echo ========================================
echo    Battle Scene Game - Lanzador
echo ========================================
echo.

:: Verificar Java y Maven
echo Verificando entorno de desarrollo...
echo.

echo Versión de Java:
java -version 2>&1
if errorlevel 1 (
    echo [X] Error: Java no está disponible
    goto :error
)
echo.

echo Versión de Maven:
mvn -version 2>&1
if errorlevel 1 (
    echo [X] Error: Maven no está disponible
    goto :error
)
echo.

:: Mostrar menú de opciones
:menu
echo Seleccione una opción:
echo.
echo 1. Compilar y ejecutar el juego (recomendado)
echo 2. Solo compilar el juego
echo 3. Solo ejecutar el juego (requiere compilación previa)
echo 4. Limpiar y recompilar todo
echo 5. Salir
echo.
set /p OPCION="Ingrese el número de opción: "

if "%OPCION%"=="1" goto :compile_and_run
if "%OPCION%"=="2" goto :compile_only
if "%OPCION%"=="3" goto :run_only
if "%OPCION%"=="4" goto :clean_and_compile
if "%OPCION%"=="5" goto :eof

echo.
echo Opción inválida
goto :menu

:compile_and_run
echo.
echo Compilando y ejecutando el juego...
call :compile
if errorlevel 1 goto :error
call :run
if errorlevel 1 goto :error
goto :menu

:compile_only
echo.
echo Compilando el juego...
call :compile
if errorlevel 1 goto :error
goto :menu

:run_only
echo.
echo Ejecutando el juego...
call :run
if errorlevel 1 goto :error
goto :menu

:clean_and_compile
echo.
echo Limpiando y recompilando todo...
mvn clean compile package
if errorlevel 1 goto :error
goto :menu

:compile
mvn compile package
exit /b

:run
mvn javafx:run
if errorlevel 1 (
    echo Intentando método alternativo...
    java --module-path "target/libs" ^
         --add-modules javafx.controls,javafx.fxml,javafx.graphics,javafx.media,javafx.base ^
         --enable-preview ^
         -jar target/battle-scene-game-1.0-SNAPSHOT.jar
)
exit /b

:error
echo.
echo [X] Se encontró un error durante la ejecución
echo    Revisa los mensajes anteriores para más detalles
pause
exit /b 1

:eof
echo.
echo Gracias por jugar Battle Scene Game
pause
exit /b 0