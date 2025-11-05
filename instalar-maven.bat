@echo off
setlocal enabledelayedexpansion

echo Instalando Maven...
echo.

:: Crear directorio para Maven
set "MAVEN_DIR=%USERPROFILE%\.m2"
if not exist "%MAVEN_DIR%" mkdir "%MAVEN_DIR%"

:: Descargar Maven
echo Descargando Maven...
powershell -Command "& {Invoke-WebRequest -Uri 'https://archive.apache.org/dist/maven/maven-3/3.9.5/binaries/apache-maven-3.9.5-bin.zip' -OutFile '%TEMP%\maven.zip'}"

:: Crear directorio para Maven
set "MAVEN_HOME=%USERPROFILE%\apache-maven-3.9.5"
if exist "%MAVEN_HOME%" rd /s /q "%MAVEN_HOME%"

:: Extraer Maven
echo Extrayendo Maven...
powershell -Command "& {Expand-Archive -Path '%TEMP%\maven.zip' -DestinationPath '%USERPROFILE%'}"

:: Configurar variables de entorno
echo Configurando variables de entorno...
setx MAVEN_HOME "%MAVEN_HOME%"
setx PATH "%PATH%;%MAVEN_HOME%\bin"

:: Limpiar
del /f /q "%TEMP%\maven.zip"

echo.
echo Maven ha sido instalado en: %MAVEN_HOME%
echo.
echo Por favor, cierra esta ventana y abre una nueva para que los cambios surtan efecto.
echo Luego ejecuta 'mvn -version' para verificar la instalación.
echo.
pause