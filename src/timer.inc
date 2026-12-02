
; Name     : TimerISR
; Purpose  : hardware interrupt 08h handler; increments tick_count every
;            timer tick and chains to original BIOS INT 08h for system clock
; Inputs   : hardware IRQ 0 timer pulse
; Outputs  : increments [tick_count]
; Changes  : none (chains to [old_int08], which executes IRET)

TimerISR:
    push ds
    push cs
    pop ds                    
 
    inc word [tick_count]      
 
    pop ds
    jmp far [cs:old_int08]      
 

; Name     : WaitNextFrame
; Purpose  : paces the game loop to 1 frame per timer tick and updates
;            the level countdown clock (time_left) once every TICKS_PER_SEC
; Inputs   : [tick_count], [last_tick], [sec_ticks], [time_left]
; Outputs  : updates [last_tick], [sec_ticks], and decrements [time_left]
; Changes  : none (AX is saved and restored)

WaitNextFrame:
    push ax
 
.spin:
    hlt                    
    mov ax, [tick_count]
    cmp ax, [last_tick]
    je .spin                  
 
    mov [last_tick], ax     
 
    inc byte [sec_ticks]
    cmp byte [sec_ticks], TICKS_PER_SEC
    jb .wnf_done
 
    mov byte [sec_ticks], 0
    cmp word [time_left], 0
    je .wnf_done
    dec word [time_left]      
 
.wnf_done:
    pop ax
    ret
