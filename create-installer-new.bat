@echo off
setlocal enabledelayedexpansion

echo Creating installer for Battle Scene Game...
echo.

:: Set Java home to Java 21
set "JAVA_HOME=C:\Program Files\Eclipse Adoptium\jdk-21.0.9.10-hotspot"
if not exist "%JAVA_HOME%" (
    echo Error: Java 21 not found at %JAVA_HOME%
    echo Please install Java 21 and try again.
    pause
    exit /b 1
)

echo Using Java from: %JAVA_HOME%
echo.

:: Add Java to PATH
set "PATH=%JAVA_HOME%\bin;%PATH%"

:: Build the project
echo Building project with Maven...
call mvn clean package
if errorlevel 1 (
    echo Error: Maven build failed.
    pause
    exit /b 1
)

:: Create temp directory for the installer
echo.
echo Creating temporary directory for installer...
set "INSTALLER_DIR=installer-temp"
if exist "%INSTALLER_DIR%" rd /s /q "%INSTALLER_DIR%"
mkdir "%INSTALLER_DIR%"

:: Copy the jar
echo Copying JAR file...
copy "target\battle-scene-game-1.0-SNAPSHOT.jar" "%INSTALLER_DIR%\"
if errorlevel 1 (
    echo Error: Could not copy JAR file.
    pause
    exit /b 1
)

:: Create the installer
echo.
echo Creating Windows installer...
jpackage ^
    --type exe ^
    --input installer-temp ^
    --dest target ^
    --name "BattleSceneGame" ^
    --main-jar battle-scene-game-1.0-SNAPSHOT.jar ^
    --main-class com.innovacab.game.scene.BattleSceneGUI ^
    --win-dir-chooser ^
    --win-shortcut ^
    --win-menu ^
    --description "Battle Scene Game" ^
    --vendor "GameNova" ^
    --copyright "Copyright © 2025 GameNova" ^
    --module-path "%JAVA_HOME%\jmods" ^
    --add-modules javafx.controls,javafx.fxml,javafx.graphics,javafx.media,javafx.base ^
    --java-options "--enable-preview"

if errorlevel 1 (
    echo Error: Failed to create installer.
    rd /s /q "%INSTALLER_DIR%"
    pause
    exit /b 1
)

:: Clean up
echo.
echo Cleaning up temporary files...
rd /s /q "%INSTALLER_DIR%"

echo.
echo Installation package has been created successfully!
echo You can find the installer at: target\BattleSceneGame.exe
echo.
pause