#Requires AutoHotkey v2.0
#SingleInstance Force

Run("notepad.exe")
WinWaitActive("ahk_class Notepad")
Sleep(500)
SendInput("{vkDC down}")
Sleep(15)
SendInput("{vkDC up}")
Sleep(500)
WinClose("ahk_class Notepad")
; Click Don't Save
if WinWaitActive("Notepad",, 2)
    SendInput("!n")
