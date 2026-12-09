ResetLevel:
    mov word [time_left], LEVEL_TIME
    mov byte [sec_ticks], 0
    call ResetMap
    call InitMario
    call InitEnemies
    mov byte [hud_dirty], 1
    ret

; Name     : GoToTitle
; Purpose  : abandons the current game (Esc) and shows the title screen
; Inputs   : none
; Outputs  : level reset, game_state = STATE_TITLE, title screen drawn
; Changes  : none

GoToTitle:
    call StopSound
    call ResetLevel
    mov byte [game_state], STATE_TITLE
    mov byte [hud_dirty], 1
    call UpdateTimerAndHUD
    call RenderLevel
    call DrawEnemies
    call DrawMario
    call DrawStateBanner
    call FlipFullBuffer
    ret

esc_was_down db 0
 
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
    mov bx, 104
    mov dx, 84
    call DrawString
    mov si, str_win_prompt
    mov bx, 96
    mov dx, 100
    call DrawString
 
.dsb_done:
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
 
enter_was_down db 0

HandleNonPlayingState:
    ; Keep the title/end-state banner visible every frame.
    call DrawStateBanner
    call FlipFullBuffer

    ; Enter is handled on the press edge, not repeatedly while held.
    mov al, SC_ENTER
    call IsKeyDown
    jnz .enter_held
    mov byte [enter_was_down], 0
    ret

.enter_held:
    cmp byte [enter_was_down], 1
    je .hnps_done
    mov byte [enter_was_down], 1

    ; Enter on Level Complete or Game Over returns to the title.
    cmp byte [game_state], STATE_WIN
    je .return_to_title
    cmp byte [game_state], STATE_GAMEOVER
    je .return_to_title

    ; Enter on the title starts a fresh game.
    cmp byte [game_state], STATE_TITLE
    jne .hnps_done
    mov word [score_lo], 0
    mov word [score_hi], 0
    mov byte [coins], 0
    mov byte [lives], START_LIVES
    call ResetLevel
    mov byte [game_state], STATE_PLAYING
    mov byte [hud_dirty], 1
    call UpdateTimerAndHUD
    mov byte [hud_dirty], 0
    call RenderLevel
    call DrawEnemies
    call DrawMario
    call FlipFullBuffer
    jmp .hnps_done

.return_to_title:
    mov byte [game_state], STATE_TITLE
    call DrawStateBanner
    call FlipFullBuffer

.hnps_done:
    ret
