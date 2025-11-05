@echo off
setlocal enabledelayedexpansion

:: Set Java home to Java 21
set "JAVA_HOME=C:\Program Files\Eclipse Adoptium\jdk-21.0.9.10-hotspot"
set "PATH=%JAVA_HOME%\bin;%PATH%"

:: Build the project
call mvn clean package

:: Create temp directory for the installer
set "INSTALLER_DIR=installer-temp"
if exist "%INSTALLER_DIR%" rd /s /q "%INSTALLER_DIR%"
mkdir "%INSTALLER_DIR%"

:: Copy the jar and dependencies
copy "target\battle-scene-game-1.0-SNAPSHOT.jar" "%INSTALLER_DIR%\"

:: Create the installer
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

:: Clean up
rd /s /q "%INSTALLER_DIR%"

echo Installer has been created in the target directory.
pause