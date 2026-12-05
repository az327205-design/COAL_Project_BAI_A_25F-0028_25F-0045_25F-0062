ResetLevel:
    mov word [time_left], LEVEL_TIME
    mov byte [sec_ticks], 0
    call ResetMap
    call InitMario
    call InitEnemies
    ret
 
DrawStateBanner:
    push ax
    push bx
    push cx
    push dx
    push si
 
    mov al, [game_state]
    cmp al, STATE_PLAYING
    je near .dsb_done
 
    push 64
    push 72
    push 192
    push 46
    push COL_TEXT
    call FillRect
 
    push 66
    push 74
    push 188
    push 42
    push 0
    call FillRect
 
    mov cl, COL_TEXT
    cmp byte [game_state], STATE_TITLE
    je .banner_title
    cmp byte [game_state], STATE_WIN
    je .banner_win
 
    mov si, str_gameover
    mov bx, 133
    mov dx, 84
    call DrawString
    mov si, str_restart
    mov bx, 85
    mov dx, 100
    call DrawString
    jmp .dsb_done
 
.banner_title:
    mov si, str_title
    mov bx, 115
    mov dx, 84
    call DrawString
    mov si, str_start
    mov bx, 100
    mov dx, 100
    call DrawString
    jmp .dsb_done
 
.banner_win:
    mov si, str_win
    mov bx, 136
    mov dx, 84
    call DrawString
    mov si, str_restart
    mov bx, 85
    mov dx, 100
    call DrawString
 
.dsb_done:
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
 
HandleNonPlayingState:
    cmp byte [hud_dirty], 1
    jne .chk_enter
    mov byte [hud_dirty], 0
    call UpdateTimerAndHUD
    call DrawStateBanner
    call FlipFullBuffer
 
.chk_enter:
    mov al, SC_ENTER
    call IsKeyDown
    jz .hnps_done
 
    cmp byte [game_state], STATE_WIN
    je .restart_level
    mov word [score_lo], 0
    mov word [score_hi], 0
    mov byte [coins], 0
    mov byte [lives], START_LIVES
 
.restart_level:
    call ResetLevel
    mov byte [game_state], STATE_PLAYING
    mov byte [hud_dirty], 1
    call UpdateTimerAndHUD
    mov byte [hud_dirty], 0
    call RenderLevel
    call DrawEnemies
    call DrawMario
    call FlipFullBuffer
 
.hnps_done:
    ret