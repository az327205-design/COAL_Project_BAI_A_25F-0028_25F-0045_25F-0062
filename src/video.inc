; SetVideoMode: switches screen to 320x200 256-color Mode 13h

SetVideoMode:
    push ax
    mov ax, 0013h
    int 10h
    pop ax
    ret
 
; SetTextMode: restores standard 80x25 text mode (03h) on exit

SetTextMode:
    push ax
    mov ax, 0003h
    int 10h
    pop ax
    ret
 

; PutPixel: draws a single pixel into [fb_seg]


PutPixel:
    push bp
    mov bp, sp
    push ax
    push bx
    push dx
    push di
    push es
 
    mov bx, [bp + 8]          
    mov dx, [bp + 6]          
    mov al, [bp + 4]           
 
    cmp bx, 0
    jl .pp_done
    cmp bx, SCREEN_W
    jge .pp_done
    cmp dx, 0
    jl .pp_done
    cmp dx, SCREEN_H
    jge .pp_done
 
  
    mov di, dx
    shl di, 8
    shl dx, 6
    add di, dx
    add di, bx
 
    mov es, [fb_seg]
    mov [es:di], al
 
.pp_done:
    pop es
    pop di
    pop dx
    pop bx
    pop ax
    pop bp
    ret 6
 

; FillRect: draws a filled rectangle into [fb_seg]


FillRect:
    push bp
    mov bp, sp
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push es
 
    mov bx, [bp + 12]       
    mov dx, [bp + 10]        
    mov si, [bp + 8]         
    mov cx, [bp + 6]          
    mov al, [bp + 4]         
 
    
    cmp dx, SCREEN_H
    jge near .fr_done
    cmp dx, 0
    jge .fr_chk_bot
    add cx, dx
    xor dx, dx
.fr_chk_bot:
    cmp cx, 0
    jle near .fr_done
    mov di, dx
    add di, cx
    cmp di, SCREEN_H
    jle .fr_clip_x
    mov cx, SCREEN_H
    sub cx, dx
 
.fr_clip_x:
  
    cmp bx, SCREEN_W
    jge near .fr_done
    cmp bx, 0
    jge .fr_chk_right
    add si, bx
    xor bx, bx
.fr_chk_right:
    cmp si, 0
    jle near .fr_done
    mov di, bx
    add di, si
    cmp di, SCREEN_W
    jle .fr_draw
    mov si, SCREEN_W
    sub si, bx
 
.fr_draw:
  
    mov di, dx
    shl di, 8
    shl dx, 6
    add di, dx
    add di, bx
 
    mov es, [fb_seg]
    cld
 
.fr_row:
    push cx
    push di
    mov cx, si
    rep stosb
    pop di
    pop cx
    add di, SCREEN_W
    loop .fr_row
 
.fr_done:
    pop es
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    pop bp
    ret 10
 

; Name     : WaitVRetrace
; Purpose  : waits for the start of the next vertical retrace so the
;            screen copy does not tear
; Inputs   : none
; Outputs  : none
; Changes  : AL, DX

WaitVRetrace:
    mov dx, 03DAh
.vr_end:
    in al, dx
    test al, 8
    jnz .vr_end
.vr_start:
    in al, dx
    test al, 8
    jz .vr_start
    ret