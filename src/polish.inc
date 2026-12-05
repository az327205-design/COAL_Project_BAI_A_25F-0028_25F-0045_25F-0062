p_was_down      db 0           
str_paused      db "PAUSED", 0
 

; AddTimeBonus: adds (time_left * 50) to score on win

AddTimeBonus:
    push ax
    push cx
    push dx
 
    mov ax, [time_left]
    mov cx, PTS_PER_SECOND     
    mul cx                    
    call AddScore
 
    mov word [time_left], 0    
    mov byte [hud_dirty], 1    
 
    pop dx
    pop cx
    pop ax
    ret
 

; CheckPause: press P to pause, press P again to resume

CheckPause:
    push ax
    push bx
    push cx
    push dx
    push si
 
    mov al, SC_P
    call IsKeyDown
    cmp al, 0
    je .p_not_held           
 
    cmp byte [p_was_down], 1
    je .cp_done                 
    mov byte [p_was_down], 1  
 
    cmp byte [game_state], STATE_PLAYING
    je .pause_game
    cmp byte [game_state], STATE_PAUSED
    je .resume_game
    jmp .cp_done
 
.pause_game:
    mov byte [game_state], STATE_PAUSED
    call StopSound
    mov si, str_paused
    mov bx, 142            
    mov dx, 90                
    mov cl, COL_TEXT
    call DrawString
    call FlipFullBuffer
    jmp .cp_done
 
.resume_game:
    mov byte [game_state], STATE_PLAYING
    mov byte [need_redraw], 1   
    jmp .cp_done
 
.p_not_held:
    mov byte [p_was_down], 0
 
.cp_done:
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
