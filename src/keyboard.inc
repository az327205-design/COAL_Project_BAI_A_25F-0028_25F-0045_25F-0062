; Name     : ClearKeys
; Purpose  : resets all 128 bytes of key_state to 0 (no keys held)
; Inputs   : none
; Outputs  : zeroes key_state[0..127] and key_extended
; Changes  : none (AX, CX, DI, ES are saved and restored)

ClearKeys:
    push ax
    push cx
    push di
    push es
 
    push ds
    pop es
    mov di, key_state
    mov cx, 128
    xor al, al
    cld
    rep stosb
    mov byte [key_extended], 0
 
    pop es
    pop di
    pop cx
    pop ax
    ret
 
; Name     : IsKeyDown
; Purpose  : checks if a specific scan code is currently held down
; Inputs   : AL = scan code (0..127, e.g., SC_LEFT, SC_SPACE, SC_ESC)
; Outputs  : Zero Flag (ZF) = 0 (JNZ) if held down, ZF = 1 (JZ) if released
; Changes  : Flags only (all registers preserved)

IsKeyDown:
    push bx
    xor bh, bh
    mov bl, al
    and bl, 7Fh               
    cmp byte [key_state + bx], 0
    pop bx
    ret

; Name     : KeyboardISR
; Purpose  : hardware interrupt 09h handler; updates key_state[0..127]
;            with 1 on key press (make) and 0 on key release (break)
; Inputs   : hardware port 60h (keyboard scan code)
; Outputs  : updates key_state array and sends EOI (20h) to PIC port 20h
; Changes  : none (interrupt handler saves/restores all used registers)

KeyboardISR:
    push ax
    push bx
    push ds
 
    push cs
    pop ds                     
 
    in al, 60h                 
 
    cmp al, 0E0h            
    jne .not_e0
    mov byte [key_extended], 1
    jmp .eoi
 
.not_e0:
    mov byte [key_extended], 0 
 
    test al, 80h             
    jnz .key_released
 
    xor bh, bh
    mov bl, al
    and bl, 7Fh
    mov byte [key_state + bx], 1
    jmp .eoi
 
.key_released:
    xor bh, bh
    mov bl, al
    and bl, 7Fh               
    mov byte [key_state + bx], 0
 
.eoi:
    in al, 61h
    mov ah, al
    or al, 80h
    out 61h, al
    mov al, ah
    out 61h, al
 
    mov al, 20h
    out 20h, al
 
    pop ds
    pop bx
    pop ax
    iret
 
; Name     : InstallHandlers
; Purpose  : saves original BIOS INT 09h (keyboard) and INT 08h (timer)
;            interrupt vectors and installs our custom real-time handlers
; Inputs   : none
; Outputs  : updates [old_int09], [old_int08], and IVT entries 08h & 09h
; Changes  : none (AX, BX, DX, ES are saved and restored)

InstallHandlers:
    push ax
    push bx
    push dx
    push es
 
    mov ax, 3509h
    int 21h                     
    mov [old_int09], bx
    mov [old_int09 + 2], es
 
    mov ax, 3508h
    int 21h                     
    mov [old_int08], bx
    mov [old_int08 + 2], es
 
    call ClearKeys
 
    cli
    mov ax, 2509h               
    mov dx, KeyboardISR
    int 21h
 
    mov ax, 2508h              
    mov dx, TimerISR
    int 21h

    mov ax, PIT_DIVISOR         ; run the timer at FRAME_RATE Hz
    call SetTimerRate
    sti
 
    pop es
    pop dx
    pop bx
    pop ax
    ret
 
; Name     : RestoreHandlers
; Purpose  : puts back the original BIOS INT 09h and INT 08h vectors
;            MUST be called before exiting to DOS so the keyboard/clock work
; Inputs   : [old_int09], [old_int08]
; Outputs  : restores original IVT entries 08h & 09h
; Changes  : none (AX, DX, DS are saved and restored)

RestoreHandlers:
    push ax
    push dx
    push ds
 
    cli
    xor ax, ax                  ; timer back to the BIOS default rate
    call SetTimerRate

    mov dx, [cs:old_int09]
    mov ds, [cs:old_int09 + 2]
    mov ax, 2509h
    int 21h
 
    mov dx, [cs:old_int08]
    mov ds, [cs:old_int08 + 2]
    mov ax, 2508h
    int 21h
    sti
 
    pop ds
    pop dx
    pop ax
    ret
