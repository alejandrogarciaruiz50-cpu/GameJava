@echo off
setlocal enabledelayedexpansion

echo Testing Battle Scene Game package...
echo.

:: Create a clean test directory
set "TEST_DIR=%USERPROFILE%\Desktop\BattleSceneGameTest"
echo Creating test directory at: %TEST_DIR%
if exist "%TEST_DIR%" rd /s /q "%TEST_DIR%"
mkdir "%TEST_DIR%"

:: Copy and extract the package
echo Copying and extracting game package...
copy "BattleSceneGame.zip" "%TEST_DIR%\"
cd "%TEST_DIR%"
powershell -Command "Expand-Archive -Path 'BattleSceneGame.zip' -DestinationPath '.'"

:: Verify files
echo.
echo Verifying package contents...
if exist "BattleSceneGame.bat" (
    echo [√] Launch script found
) else (
    echo [X] Launch script missing
)

if exist "battle-scene-game-1.0-SNAPSHOT.jar" (
    echo [√] Game JAR found
) else (
    echo [X] Game JAR missing
)

if exist "README.txt" (
    echo [√] Documentation found
) else (
    echo [X] Documentation missing
)

:: Check Java version
echo.
echo Checking Java version...
java -version 2>nul
if errorlevel 1 (
    echo [!] Java not found in PATH
    echo Please install Java 21 from: https://adoptium.net/temurin/releases/?version=21
) else (
    echo [√] Java found in system
)

echo.
echo Would you like to try running the game? (Y/N)
set /p LAUNCH=
if /i "%LAUNCH%"=="Y" (
    echo.
    echo Launching game...
    call BattleSceneGame.bat
)

cd ..
echo.
echo Test complete. The game is installed at: %TEST_DIR%
echo You can run the game anytime by running BattleSceneGame.bat in that directory.
echo.
pause