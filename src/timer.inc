
; Name     : TimerISR
; Purpose  : hardware interrupt 08h handler; increments tick_count on every
;            timer tick. The timer runs at FRAME_RATE ticks per second, so
;            the original BIOS handler (system clock) is chained only on
;            BIOS_STEP of every BIOS_DIV ticks to keep the DOS clock correct.
; Inputs   : hardware IRQ 0 timer pulse
; Outputs  : increments [tick_count]
; Changes  : none

TimerISR:
    push ds
    push ax
    push cs
    pop ds

    inc word [tick_count]

    add byte [bios_acc], BIOS_STEP
    cmp byte [bios_acc], BIOS_DIV
    jb .ti_eoi
    sub byte [bios_acc], BIOS_DIV
    pop ax
    pop ds
    jmp far [cs:old_int08]      ; BIOS handler sends EOI and executes IRET

.ti_eoi:
    mov al, 20h
    out 20h, al                 ; end of interrupt to the PIC
    pop ax
    pop ds
    iret

bios_acc db 0


; Name     : SetTimerRate
; Purpose  : programs PIT channel 0 (the INT 08h timer)
; Inputs   : AX = divisor (0 restores the BIOS default of about 18.2 Hz)
; Outputs  : timer 0 reprogrammed
; Changes  : none

SetTimerRate:
    push ax
    mov al, 36h                 ; channel 0, lo/hi byte, rate generator
    out 43h, al
    pop ax
    out 40h, al
    mov al, ah
    out 40h, al
    ret


; Name     : WaitNextFrame
; Purpose  : paces the game loop to 1 frame per timer tick. (The level clock
;            is counted in UpdateTimerAndHUD, only while playing.)
; Inputs   : [tick_count], [last_tick]
; Outputs  : updates [last_tick]
; Changes  : none (AX is saved and restored)

WaitNextFrame:
    push ax
 
.spin:
    hlt                    
    mov ax, [tick_count]
    cmp ax, [last_tick]
    je .spin                  
 
    mov [last_tick], ax     
 
    pop ax
    ret
