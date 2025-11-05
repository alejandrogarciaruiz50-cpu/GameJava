@echo off
setlocal enabledelayedexpansion

echo =============================================
echo       Battle Scene Game - Diagnóstico
echo =============================================
echo.

echo Verificando Java...
echo ------------------
java -version 2>&1
echo.

echo Verificando Maven...
echo -------------------
mvn -version 2>&1
echo.

echo Verificando variables de entorno...
echo ---------------------------------
echo JAVA_HOME: %JAVA_HOME%
echo.
echo PATH: %PATH%
echo.

echo Verificando archivos del proyecto...
echo ----------------------------------
if exist "pom.xml" (
    echo [√] pom.xml encontrado
) else (
    echo [X] pom.xml no encontrado
)

if exist "target\battle-scene-game-1.0-SNAPSHOT.jar" (
    echo [√] JAR del juego encontrado
) else (
    echo [X] JAR del juego no encontrado
)

echo.
echo Intentando compilar el proyecto...
echo --------------------------------
call mvn clean compile

echo.
echo ¿Deseas intentar ejecutar el juego? (S/N)
set /p EJECUTAR=

if /i "%EJECUTAR%"=="S" (
    echo.
    echo Ejecutando el juego...
    echo ---------------------
    call mvn javafx:run
)

pause