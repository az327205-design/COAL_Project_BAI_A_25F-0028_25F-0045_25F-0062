snd_ptr         dw 0            
snd_timer       db 0            
 
; PIT frequency = 1,193,182 Hz / divisor
 
sfx_jump:
    dw 5400, 2                 
    dw 4050, 2               
    dw 3040, 3                
    dw 0
 
sfx_coin:
    dw 2415, 2                 
    dw 1810, 5                 
    dw 0
 
sfx_stomp:
    dw 7000, 2                 
    dw 9500, 3                 
    dw 0
 
sfx_powerup:
    dw 4560, 2                
    dw 3619, 2                 
    dw 3043, 2                
    dw 2280, 4               
    dw 0
 
sfx_hurt:
    dw 3619, 3                  
    dw 5423, 3                 
    dw 7239, 4              
    dw 0
 
sfx_win:
    dw 4560, 3                  
    dw 3619, 3                
    dw 3043, 3                
    dw 2280, 7                 
    dw 0
 

; PlaySound: queues note table DS:SI to start on next frame tick
PlaySound:
    mov [snd_ptr], si
    mov byte [snd_timer], 0
    ret
 
; StopSound: silences PC speaker (port 61h bits 0..1 = 0)
StopSound:
    push ax
    mov word [snd_ptr], 0
    mov byte [snd_timer], 0
    in al, 61h
    and al, 0FCh
    out 61h, al
    pop ax
    ret
 
; UpdateSound: called once per frame in .game_loop
UpdateSound:
    push ax
    push dx
    push si
 
    mov si, [snd_ptr]
    cmp si, 0
    je .us_done
 
    cmp byte [snd_timer], 0
    je .us_next_note
    dec byte [snd_timer]
    jnz .us_done
 
.us_next_note:
    mov ax, [si]               
    cmp ax, 0
    je .us_stop               
 
    mov dl, [si + 2]          
    mov [snd_timer], dl
    add word [snd_ptr], 4   
 
    push ax
    mov al, 0B6h
    out 43h, al
    pop ax
    out 42h, al                
    mov al, ah
    out 42h, al                
 
    in al, 61h
    or al, 03h               
    out 61h, al
    jmp .us_done
 
.us_stop:
    call StopSound
 
.us_done:
    pop si
    pop dx
    pop ax
    ret
