@echo off
setlocal enabledelayedexpansion

echo Creating portable package for Battle Scene Game...
echo.

:: Set Java home to Java 21
set "JAVA_HOME=C:\Program Files\Eclipse Adoptium\jdk-21.0.9.10-hotspot"
set "PATH=%JAVA_HOME%\bin;%PATH%"

:: Build the project
echo Building project with Maven...
call mvn clean package

:: Create distribution directory
set "DIST_DIR=dist"
if exist "%DIST_DIR%" rd /s /q "%DIST_DIR%"
mkdir "%DIST_DIR%"

:: Copy the jar
copy "target\battle-scene-game-1.0-SNAPSHOT.jar" "%DIST_DIR%\"

:: Create launcher script
echo @echo off > "%DIST_DIR%\run-game.bat"
echo set "JAVA_HOME=%%~dp0jdk" >> "%DIST_DIR%\run-game.bat"
echo set "PATH=%%JAVA_HOME%%\bin;%%PATH%%" >> "%DIST_DIR%\run-game.bat"
echo java --enable-preview -jar battle-scene-game-1.0-SNAPSHOT.jar >> "%DIST_DIR%\run-game.bat"

:: Copy JDK
echo Copying JDK...
xcopy /E /I /H "%JAVA_HOME%" "%DIST_DIR%\jdk"

:: Create ZIP file
echo Creating ZIP file...
powershell Compress-Archive -Path "%DIST_DIR%\*" -DestinationPath "BattleSceneGame.zip" -Force

:: Clean up
rd /s /q "%DIST_DIR%"

echo.
echo Portable package has been created successfully!
echo You can find the package at: BattleSceneGame.zip
echo.
pause