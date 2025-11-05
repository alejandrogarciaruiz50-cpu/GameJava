@echo off
setlocal enabledelayedexpansion

echo =============================================
echo          Battle Scene Game - Inicio
echo =============================================
echo.

:: Detectar Java automáticamente
set "JAVA_PATHS=C:\Program Files\Eclipse Adoptium\jdk-21.0.9.10-hotspot;C:\Program Files\Java\jdk-21;C:\Program Files\Eclipse Adoptium\jdk-21"

for %%i in (%JAVA_PATHS%) do (
    if exist "%%i\bin\java.exe" (
        set "JAVA_HOME=%%i"
        goto :found_java
    )
)

echo [X] No se encontró Java 21 en las rutas predeterminadas
echo    Por favor, instala Java 21 desde: https://adoptium.net/temurin/releases/?version=21
goto :error

:found_java
echo [√] Java encontrado en: %JAVA_HOME%
set "PATH=%JAVA_HOME%\bin;%PATH%"

:: Verificar versión de Java
java -version 2>&1 | find "21" > nul
if errorlevel 1 (
    echo [X] La versión de Java no es 21
    goto :error
)

echo [√] Versión de Java correcta
echo.

:: Compilar el proyecto
echo Compilando el proyecto...
call mvn clean package
if errorlevel 1 (
    echo [X] Error al compilar el proyecto
    goto :error
)

echo [√] Proyecto compilado correctamente
echo.

:: Intentar diferentes métodos de ejecución
echo Intentando ejecutar el juego...
echo.

:: Método 1: Maven JavaFX plugin
echo Método 1: Usando Maven JavaFX plugin...
call mvn javafx:run
if not errorlevel 1 goto :eof

:: Método 2: Java directo con módulos
echo.
echo Método 2: Usando Java con módulos...
java --module-path "target/libs" --add-modules javafx.controls,javafx.fxml,javafx.graphics,javafx.media,javafx.base --enable-preview -jar target/battle-scene-game-1.0-SNAPSHOT.jar
if not errorlevel 1 goto :eof

:: Método 3: Java con classpath
echo.
echo Método 3: Usando Java con classpath...
java -cp "target/battle-scene-game-1.0-SNAPSHOT.jar;target/libs/*" --enable-preview com.innovacab.game.scene.BattleSceneGUI
if not errorlevel 1 goto :eof

:error
echo.
echo [!] Se encontraron errores al ejecutar el juego
echo    Revisa los mensajes anteriores para más detalles
pause
exit /b 1

:eof
echo.
echo [√] Juego finalizado correctamente
pause