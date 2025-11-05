@echo off
setlocal enabledelayedexpansion

echo Creating portable package for Battle Scene Game...
echo.

:: Set Java home to Java 21
set "JAVA_HOME=C:\Program Files\Eclipse Adoptium\jdk-21.0.9.10-hotspot"
set "PATH=%JAVA_HOME%\bin;%PATH%"

:: Clean previous builds
rmdir /s /q "dist" 2>nul
del /f /q "BattleSceneGame.zip" 2>nul

:: Build the project
echo Building project with Maven...
call mvn clean package

:: Create distribution directory
mkdir dist
mkdir dist\lib

:: Copy the jar and create launcher
echo Creating portable package structure...
copy "target\battle-scene-game-1.0-SNAPSHOT.jar" "dist\"

:: Create simple launcher
echo @echo off > "dist\BattleSceneGame.bat"
echo echo Starting Battle Scene Game... >> "dist\BattleSceneGame.bat"
echo echo. >> "dist\BattleSceneGame.bat"
echo java -jar battle-scene-game-1.0-SNAPSHOT.jar >> "dist\BattleSceneGame.bat"
echo pause >> "dist\BattleSceneGame.bat"

:: Create readme
echo Battle Scene Game >> "dist\README.txt"
echo ================= >> "dist\README.txt"
echo. >> "dist\README.txt"
echo Requirements: >> "dist\README.txt"
echo - Java 21 or later installed on your system >> "dist\README.txt"
echo. >> "dist\README.txt"
echo To run the game: >> "dist\README.txt"
echo 1. Double-click on BattleSceneGame.bat >> "dist\README.txt"
echo. >> "dist\README.txt"
echo If you have any issues: >> "dist\README.txt"
echo 1. Make sure Java 21 or later is installed >> "dist\README.txt"
echo 2. Make sure java.exe is in your system PATH >> "dist\README.txt"

:: Create ZIP file
echo Creating ZIP package...
powershell Compress-Archive -Path "dist\*" -DestinationPath "BattleSceneGame.zip" -Force

:: Clean up
rmdir /s /q "dist"

echo.
echo Package created successfully!
echo File: BattleSceneGame.zip
echo.
pause