#Requires AutoHotkey v2.0
#SingleInstance Force
#WinActivateForce
ProcessSetPriority "High"
ListLines 0
SendMode "Input" 

A_MaxHotkeysPerInterval := 2000

; === FIX STUTTERING (Force 1ms Windows Timer) ===
DllCall("winmm\timeBeginPeriod", "UInt", 1)
OnExit((*) => DllCall("winmm\timeEndPeriod", "UInt", 1))

; === GLOBAL VARIABLES ===
global macroEnabled := false
global primaryRoutine := "None"   
global secondaryRoutine := "None"       
global currentSlot := 1          
global currentRoutine := "None"   

global dpi := 800
global sensGeneral := 50
global sensVertikal := 1.0

; Tracking variabel untuk Smoothing
global remainY := 0.0
global remainX := 0.0

global semiFullAutoMode := false 
global playerStance := 0 ; 0: Stand, 1: Crouch, 2: Prone
global stanceMultiplier := Map(0, 1.26, 1, 1.0, 2, 0.5)
global adsActive := false  
global txtCurrentWeapon, txtSlotStatus, txtMacroStatus
global lastX1State := false
global lastX2State := false

; === TIMING GLOBALS ===
global QPC_Freq := 0
DllCall("QueryPerformanceFrequency", "Int64*", &QPC_Freq)

; Initial Load
global routineProfiles := LoadWeaponProfiles()

; === MAIN GUI ===
guiRPA := Gui()
guiRPA.Title := "RPA Controller V1"
guiRPA.SetFont("s10", "Segoe UI")
guiRPA.BackColor := "1E1E1E"
guiRPA.SetFont("cWhite")

guiRPA.Add("Text", "x20 y20 w100", "Status:")
txtMacroStatus := guiRPA.Add("Text", "x+5 yp w100 cRed", "OFF")

guiRPA.Add("Text", "x20 y+10 w100", "Active Slot:")
txtSlotStatus := guiRPA.Add("Text", "x+5 yp w100 cAqua", "1 (Primary)")

guiRPA.Add("Text", "x20 y+10 w100", "Routine:")
txtCurrentWeapon := guiRPA.Add("Text", "x+5 yp w120 cYellow", "None")

btnCalibrate := guiRPA.Add("Button", "x20 y+20 w100 h30 cBlack", "Calibrate")
btnCalibrate.OnEvent("Click", ShowCalibration)

btnSettings := guiRPA.Add("Button", "x+10 yp w100 h30 cBlack", "Reload INI")
btnSettings.OnEvent("Click", ReloadConfig)

btnStanceCal := guiRPA.Add("Button", "x20 y+10 w210 h30 cBlack", "Stance Config")
btnStanceCal.OnEvent("Click", ShowStanceCalibration)

guiRPA.Show("x100 y100 AutoSize")

; === HOOKLESS TRIGGER INITIALIZATION ===
SetTimer(WatchTrigger, 10)

; === HOTKEYS ===
Hotkey("F1", ToggleMacro)
Hotkey("F2", (*) => LoadRoutinePrimary("Profile_A"))
Hotkey("F3", (*) => LoadRoutinePrimary("Profile_B")) 
Hotkey("F4", (*) => LoadRoutinePrimary("Profile_C"))
Hotkey("F5", (*) => LoadRoutinePrimary("Profile_D"))

Hotkey("Numpad1", (*) => LoadRoutineSecondary("Config_1"))
Hotkey("Numpad2", (*) => LoadRoutineSecondary("Config_2"))
Hotkey("Numpad3", (*) => LoadRoutineSecondary("Config_3"))
Hotkey("Numpad4", (*) => LoadRoutineSecondary("Config_4"))

~*1:: SwitchToSlot(1)
~*2:: SwitchToSlot(2)

; === STANCE ===
~*v:: {
    global playerStance := 1
}
~*v Up:: {
    global playerStance := 0
}
~*z:: {
    global playerStance := (playerStance == 2) ? 0 : 2
}
~*Space:: {
    global playerStance := 0 
}

; === HOOKLESS WATCH LOOP ===
WatchTrigger() {
    global macroEnabled, adsActive, lastX1State, lastX2State
    
    ; 1. Cek XButton1 & XButton2 lewat Hook
    x1State := GetKeyState("XButton1", "P")
    x2State := GetKeyState("XButton2", "P")
    
    if (x1State && !lastX1State) {
        ToggleSemiFullAuto()
    }
    lastX1State := x1State
    
    if (x2State && !lastX2State) {
        ToggleMacro()
    }
    lastX2State := x2State
    
    ; 2. Cek Klik Kiri & Klik Kanan
    lDown := GetKeyState("LButton", "P")
    rDown := GetKeyState("RButton", "P")
    
    adsActive := rDown
    
    if (macroEnabled && lDown && rDown) {
        SetTimer(WatchTrigger, 0)
        
        global currentSlot, semiFullAutoMode
        if (semiFullAutoMode) {
            HandleRapidFire() 
        } else if (currentSlot == 2) {
            HandleRoutineBeta() 
        } else {
            HandleRoutineAlpha() 
        }
        
        SetTimer(WatchTrigger, 10)
    }
}

; === 1. AR ENGINE (Interpolated Pattern) ===
HandleRoutineAlpha() {
    global currentRoutine, routineProfiles, sensVertikal, sensGeneral, playerStance, stanceMultiplier
    global remainY, remainX, QPC_Freq
    
    if !routineProfiles.Has(currentRoutine)
        return
    
    wData := routineProfiles[currentRoutine]
    rpm := wData.Has("rpm") ? wData["rpm"] : 600
    patternArrY := wData.Has("pattern") ? wData["pattern"] : [10]
    patternArrX := wData.Has("patternX") ? wData["patternX"] : [0] 
    
    lenY := patternArrY.Length
    lenX := patternArrX.Length
    if (lenY == 0)
        return
    if (lenX == 0) {
        patternArrX := [0]
        lenX := 1
    }
    
    sensFactor := sensVertikal / (sensGeneral / 100)
    bulletsPerSec := rpm / 60
    
    remainY := 0.0
    remainX := 0.0
    
    startTick := 0
    DllCall("QueryPerformanceCounter", "Int64*", &startTick)
    prevTick := startTick
    
    Loop {
        lDown := GetKeyState("LButton", "P")
        rDown := GetKeyState("RButton", "P")
        if !(lDown && rDown)
            break
            
        currTick := 0
        DllCall("QueryPerformanceCounter", "Int64*", &currTick)
        dt := (currTick - prevTick) / QPC_Freq
        totalElapsed := (currTick - startTick) / QPC_Freq
        
        if (dt > 0.007) {
            prevTick := currTick 
            if (dt > 0.050) 
                dt := 0.050
                
            bulletsFired := totalElapsed * bulletsPerSec
            currIndex := Floor(bulletsFired) + 1
            fraction := bulletsFired - Floor(bulletsFired) 
            
            idx1Y := (currIndex <= lenY) ? currIndex : lenY
            idx2Y := (currIndex + 1 <= lenY) ? currIndex + 1 : lenY
            powerY := (patternArrY[idx1Y] * (1.0 - fraction)) + (patternArrY[idx2Y] * fraction)
            
            idx1X := (currIndex <= lenX) ? currIndex : lenX
            idx2X := (currIndex + 1 <= lenX) ? currIndex + 1 : lenX
            powerX := (patternArrX[idx1X] * (1.0 - fraction)) + (patternArrX[idx2X] * fraction)
            
            shiftDown := GetKeyState("Shift", "P")
            breathMult := shiftDown ? (wData.Has("breath_mult") ? wData["breath_mult"] : 1.0) : 1.0
            multiplier := sensFactor * breathMult * stanceMultiplier[playerStance]
            
            pixelsPerSecY := powerY * bulletsPerSec * multiplier
            pixelsPerSecX := powerX * bulletsPerSec * multiplier
            
            totalY := (pixelsPerSecY * dt) + remainY
            totalX := (pixelsPerSecX * dt) + remainX
            
            moveIntY := Round(totalY) 
            moveIntX := Round(totalX)
            
            remainY := totalY - moveIntY 
            remainX := totalX - moveIntX
            
            if (moveIntY != 0 || moveIntX != 0)
                DllCall("mouse_event", "UInt", 0x0001, "Int", moveIntX, "Int", moveIntY, "UInt", 0, "UPtr", 0)
        }
        
        DllCall("Sleep", "UInt", 1) 
    }
}

; === 2. DMR ENGINE (Forced Auto-Tap + AR Interpolation) ===
HandleRoutineBeta() {
    global currentRoutine, routineProfiles, sensVertikal, sensGeneral, playerStance, stanceMultiplier
    global remainY, QPC_Freq
    
    if !routineProfiles.Has(currentRoutine)
        return
    
    wData := routineProfiles[currentRoutine]
    
    ; Setup parameter seperti AR
    rpm := wData.Has("rpm") ? wData["rpm"] : 350
    patternArrY := wData.Has("pattern") ? wData["pattern"] : [15]
    lenY := patternArrY.Length
    
    sensFactor := sensVertikal / (sensGeneral / 100)
    bulletsPerSec := rpm / 60
    shotInterval := 1.0 / bulletsPerSec
    
    remainY := 0.0
    lastShotIndex := 0
    
    startTick := 0
    DllCall("QueryPerformanceCounter", "Int64*", &startTick)
    prevTick := startTick
    
    ; Eksekusi tembakan pertama instan pake tombol keyboard '\' (vkDC, ditahan 15ms)
    SendInput("{vkDC down}")
    DllCall("Sleep", "UInt", 15)
    SendInput("{vkDC up}")
    lastShotIndex := 1
    
    ; Parameter Kick-Recovery Curve
    kickDur := 0.080         ; 80ms fase kick
    transDur := 0.100        ; 100ms fase transisi
    kickShare := 0.75        ; 75% kekuatan ditarik di awal
    transShare := 0.25       ; 25% kekuatan di transisi
    
    Loop {
        ; Berhenti jika klik dilepas
        lDown := GetKeyState("LButton", "P")
        rDown := GetKeyState("RButton", "P")
        if !(lDown && rDown)
            break
            
        currTick := 0
        DllCall("QueryPerformanceCounter", "Int64*", &currTick)
        dt := (currTick - prevTick) / QPC_Freq
        totalElapsed := (currTick - startTick) / QPC_Freq
        
        if (dt > 0.007) {
            prevTick := currTick 
            if (dt > 0.050) 
                dt := 0.050
                
            expectedShots := totalElapsed * bulletsPerSec
            
            ; 1. Eksekusi Klik Presisi berdasarkan sisa waktu RPM lewat keyboard '\' (vkDC, ditahan 15ms)
            if (Floor(expectedShots) >= lastShotIndex) {
                SendInput("{vkDC down}")
                DllCall("Sleep", "UInt", 15)
                SendInput("{vkDC up}")
                lastShotIndex := Floor(expectedShots) + 1
            }
            
            ; Lacak index peluru saat ini
            currIndex := lastShotIndex
            
            ; Hitung waktu sejak peluru saat ini keluar
            currentShotStartTick := startTick + ((currIndex - 1) * shotInterval * QPC_Freq)
            elapsedInShot := (currTick - currentShotStartTick) / QPC_Freq
            
            ; Ambil base power dari pattern
            idx1Y := (currIndex <= lenY) ? currIndex : lenY
            idx2Y := (currIndex + 1 <= lenY) ? currIndex + 1 : lenY
            
            ; Interpolasi pattern base power
            fraction := expectedShots - Floor(expectedShots)
            powerY := (patternArrY[idx1Y] * (1.0 - fraction)) + (patternArrY[idx2Y] * fraction)
            
            shiftDown := GetKeyState("Shift", "P")
            breathMult := shiftDown ? (wData.Has("breath_mult") ? wData["breath_mult"] : 1.0) : 1.0
            multiplier := sensFactor * breathMult * stanceMultiplier[playerStance]
            
            totalPullY := powerY * multiplier
            
            ; Distribusi tarikan non-linear (Kick-Recovery Curve)
            if (elapsedInShot < kickDur) {
                pullSpeedY := (totalPullY * kickShare) / kickDur
            } else if (elapsedInShot < kickDur + transDur) {
                pullSpeedY := (totalPullY * transShare) / transDur
            } else {
                pullSpeedY := 0.0
            }
            
            moveFloatY := pullSpeedY * dt
            totalY := moveFloatY + remainY
            moveIntY := Round(totalY)
            remainY := totalY - moveIntY
            
            if (moveIntY != 0)
                DllCall("mouse_event", "UInt", 0x0001, "Int", 0, "Int", moveIntY, "UInt", 0, "UPtr", 0)
        }
        
        DllCall("Sleep", "UInt", 1) 
    }
}

; === 3. RAPID FIRE ENGINE (Pistol) ===
HandleRapidFire() {
    global currentRoutine, routineProfiles, sensVertikal, sensGeneral, playerStance, stanceMultiplier
    global remainY, QPC_Freq
    
    if !routineProfiles.Has(currentRoutine)
        return
    
    wData := routineProfiles[currentRoutine]
    sensFactor := sensVertikal / (sensGeneral / 100)
    basePull := wData.Has("pull") ? wData["pull"] : 10
    rpm := wData.Has("rpm") ? wData["rpm"] : 300 
    fireRateMs := 1000 / (rpm / 60) 
    
    startTick := 0
    DllCall("QueryPerformanceCounter", "Int64*", &startTick)
    nextShotTick := startTick
    
    Loop {
        lDown := GetKeyState("LButton", "P")
        rDown := GetKeyState("RButton", "P")
        if !(lDown && rDown)
            break
            
        currTick := 0
        DllCall("QueryPerformanceCounter", "Int64*", &currTick)
        
        if (currTick >= nextShotTick) {
            SendInput("{vkDC down}")
            DllCall("Sleep", "UInt", 15)
            SendInput("{vkDC up}")
            
            shiftDown := GetKeyState("Shift", "P")
            breathMult := shiftDown ? 0.8 : 1.0
            pull := basePull * sensFactor * stanceMultiplier[playerStance] * breathMult
            
            totalY := pull + remainY
            moveIntY := Round(totalY)
            remainY := totalY - moveIntY
            
            if (moveIntY != 0)
                DllCall("mouse_event", "UInt", 0x0001, "Int", 0, "Int", moveIntY, "UInt", 0, "UPtr", 0)
                
            nextShotTick += (fireRateMs * QPC_Freq / 1000)
            
            DllCall("QueryPerformanceCounter", "Int64*", &checkTick := 0)
            if (nextShotTick < checkTick)
                nextShotTick := checkTick
        }
        
        DllCall("Sleep", "UInt", 1)
    }
}

; === UTILS & LOAD CONFIG ===
LoadRoutinePrimary(name) {
    global primaryRoutine, semiFullAutoMode
    primaryRoutine := name
    semiFullAutoMode := false
    SwitchToSlot(1) 
}

LoadRoutineSecondary(name) {
    global secondaryRoutine, semiFullAutoMode, currentSlot, currentRoutine, txtCurrentWeapon
    secondaryRoutine := name
    semiFullAutoMode := false
    if (currentSlot == 2) {
        currentRoutine := secondaryRoutine
        txtCurrentWeapon.Text := secondaryRoutine " (DMR)"
        txtCurrentWeapon.Opt("cAqua")
    }
    SoundBeep(1200, 100) 
}

SwitchToSlot(slotNum) {
    global currentSlot, currentRoutine, primaryRoutine, secondaryRoutine, txtCurrentWeapon, txtSlotStatus, semiFullAutoMode
    currentSlot := slotNum
    semiFullAutoMode := false
    if (slotNum == 1) {
        currentRoutine := (primaryRoutine == "None") ? "No Primary" : primaryRoutine
        txtSlotStatus.Text := "1 (Primary)"
        txtSlotStatus.Opt("cAqua")
        txtCurrentWeapon.Text := currentRoutine
        txtCurrentWeapon.Opt("cYellow")
    } else {
        currentRoutine := (secondaryRoutine == "None") ? "No DMR" : secondaryRoutine
        txtSlotStatus.Text := "2 (DMR)"
        txtSlotStatus.Opt("cFuchsia")
        txtCurrentWeapon.Text := currentRoutine
        txtCurrentWeapon.Opt("cAqua")
    }
    SoundBeep(slotNum == 1 ? 900 : 1400, 100)
}

ToggleMacro(*) {
    global macroEnabled, txtMacroStatus
    macroEnabled := !macroEnabled
    txtMacroStatus.Text := macroEnabled ? "ON" : "OFF"
    txtMacroStatus.Opt("c" (macroEnabled ? "Lime" : "Red"))
    SoundBeep(macroEnabled ? 1500 : 1000, 100)
}

ToggleSemiFullAuto(*) {
    global semiFullAutoMode, currentRoutine, txtCurrentWeapon, currentSlot
    semiFullAutoMode := !semiFullAutoMode
    if (semiFullAutoMode) {
        txtCurrentWeapon.Text := "Mode: RAPID FIRE"
        txtCurrentWeapon.Opt("cRed")
        SoundBeep(1500, 100)
    } else {
        SwitchToSlot(currentSlot) 
        SoundBeep(800, 100)
    }
}

ShowCalibration(*) {
    calGui := Gui()
    calGui.Title := "Calibration"
    calGui.Add("Text",, "DPI:")
    dpiEdit := calGui.Add("Edit", "w60", Format("{:g}", dpi))
    calGui.Add("Text",, "Gen Sens:")
    gsEdit := calGui.Add("Edit", "w60", Format("{:g}", sensGeneral))
    calGui.Add("Text",, "Vert Sens:")
    vsEdit := calGui.Add("Edit", "w60", Format("{:g}", sensVertikal))
    
    SaveCalibration(*) {
        global dpi, sensGeneral, sensVertikal
        dpi := Number(dpiEdit.Value)
        sensGeneral := Number(gsEdit.Value)
        sensVertikal := Number(vsEdit.Value)
        
        configFile := "routine_config.ini"
        IniWrite(Format("{:g}", dpi), configFile, "Settings", "dpi")
        IniWrite(Format("{:g}", sensGeneral), configFile, "Settings", "sensGeneral")
        IniWrite(Format("{:g}", sensVertikal), configFile, "Settings", "sensVertikal")
        
        calGui.Destroy()
    }
    
    calGui.Add("Button", "default w80", "Save").OnEvent("Click", SaveCalibration)
    calGui.Show()
}

ShowStanceCalibration(*) {
    calGui := Gui()
    calGui.Title := "Stance Multiplier"
    global stanceMultiplier
    
    calGui.Add("Text",, "Stand (0):"), e0 := calGui.Add("Edit", "w60", Format("{:g}", stanceMultiplier[0]))
    calGui.Add("Text",, "Crouch (1):"), e1 := calGui.Add("Edit", "w60", Format("{:g}", stanceMultiplier[1]))
    calGui.Add("Text",, "Prone (2):"), e2 := calGui.Add("Edit", "w60", Format("{:g}", stanceMultiplier[2]))
    
    SaveStance(*) {
        global stanceMultiplier
        stanceMultiplier[0] := Number(e0.Value)
        stanceMultiplier[1] := Number(e1.Value)
        stanceMultiplier[2] := Number(e2.Value)
        calGui.Destroy()
    }
    
    calGui.Add("Button", "default w80", "Save").OnEvent("Click", SaveStance)
    calGui.Show()
}

ReloadConfig(*) {
    global routineProfiles := LoadWeaponProfiles()
    MsgBox("Config Reloaded", "Success")
}

LoadWeaponProfiles() {
    global dpi, sensGeneral, sensVertikal
    configFile := "routine_config.ini"
    loaded := Map()
    if !FileExist(configFile)
        return loaded
    
    curr := ""
    loop read, configFile {
        line := Trim(A_LoopReadLine)
        if (line == "" || SubStr(line, 1, 1) == ";")
            continue
            
        if RegExMatch(line, "^\[(.*)\]$", &m) {
            curr := m[1]
            loaded[curr] := Map()
        } else if (curr != "" && RegExMatch(line, "^(\w+)=(.*)$", &kv)) {
            key := kv[1]
            val := kv[2]
            
            if (curr = "Settings") {
                if (key = "dpi")
                    dpi := Number(val)
                else if (key = "sensGeneral")
                    sensGeneral := Number(val)
                else if (key = "sensVertikal")
                    sensVertikal := Number(val)
            } else if (key = "pattern" || key = "patternX") {
                strArr := StrSplit(val, ",")
                numArr := []
                for item in strArr
                    numArr.Push(IsNumber(Trim(item)) ? Number(Trim(item)) : 0)
                loaded[curr][key] := numArr
            } else {
                loaded[curr][key] := IsNumber(val) ? Number(val) : val
            }
        }
    }
    return loaded
}