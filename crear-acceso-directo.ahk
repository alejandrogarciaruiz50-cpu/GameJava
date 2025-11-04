; Script generado para crear un acceso directo al juego
#NoEnv
#SingleInstance Force

; Ruta al archivo BAT
batPath = %A_ScriptDir%\BattleSceneGame.bat

; Crear acceso directo en el escritorio
FileCreateShortcut, %batPath%, %A_Desktop%\Battle Scene Game.lnk, %A_ScriptDir%,, Battle Scene Game - INNOVACAB,, %batPath%, 1

MsgBox, Acceso directo creado en el escritorio!
ExitApp