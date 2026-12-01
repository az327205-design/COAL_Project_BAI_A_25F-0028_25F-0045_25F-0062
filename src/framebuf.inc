; FlipBackBuffer: copies game area (rows 16..191) from [fb_seg] to VGA screen (0A000h) in one burst
FlipBackBuffer:
    push ax
    push cx
    push si
    push di
    push ds
    push es
 
    mov ax, VIDEO_SEG
    mov es, ax
    mov ax, [fb_seg]
    mov ds, ax
 
    mov si, HUD_HEIGHT * SCREEN_W 
    mov di, si
    mov cx, (VISIBLE_H - HUD_HEIGHT) * SCREEN_W / 2 
    cld
    rep movsw
 
    pop es
    pop ds
    pop di
    pop si
    pop cx
    pop ax
    ret

; FlipFullBuffer: copies entire 320x200 screen (including HUD) from [fb_seg] to VGA screen (0A000h)
FlipFullBuffer:
    push ax
    push cx
    push si
    push di
    push ds
    push es
 
    mov ax, VIDEO_SEG
    mov es, ax
    mov ax, [fb_seg]
    mov ds, ax
 
    xor si, si
    xor di, di
    mov cx, SCREEN_W * SCREEN_H / 2    
    cld
    rep movsw
 
    pop es
    pop ds
    pop di
    pop si
    pop cx
    pop ax
    ret
