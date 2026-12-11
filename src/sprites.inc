; Name     : DrawSprite16
; Purpose  : draws a 16x16 bitmap sprite at screen (BX, DX) with transparency
;            and optional horizontal mirroring (flip = 0 right, 1 left)
; Inputs   : SI = pointer to 256-byte (16x16) sprite bitmap
;            BX = screen left X (signed), DX = screen top Y (signed)
;            AL = flip flag (0 = normal right-facing, 1 = mirrored left-facing)
; Outputs  : draws non-zero pixels via PutPixel (clips automatically)
; Changes  : none (all registers saved and restored)

DrawSprite16:
    push ax
    push bx
    push cx
    push dx
    push si
    push di
 
    cmp bx, -16
    jle near .ds_done
    cmp bx, SCREEN_W
    jge near .ds_done
 
    mov [ds_flip], al          
    mov [ds_base_x], bx       
    mov [ds_curr_y], dx         
 
    mov cx, 16               
.row_loop:
    push cx                    
 
    mov bx, [ds_base_x]       
    xor di, di                  
 
.col_loop:
    push bx                   
    mov bx, si                
 
    cmp byte [ds_flip], 0
    je .no_flip
    mov ax, 15
    sub ax, di                 
    add bx, ax
    mov al, [bx]                
    jmp .got_pixel
 
.no_flip:
    mov al, [bx + di]           
 
.got_pixel:
    pop bx                     
 
    cmp al, 0                 
    je .next_col
 
    xor ah, ah
    push bx                   
    push word [ds_curr_y]      
    push ax                    
    call PutPixel              

.next_col:
    inc bx                    
    inc di                     
    cmp di, 16
    jb .col_loop
 
    add si, 16                  
    inc word [ds_curr_y]       
    pop cx                     
    loop .row_loop
 
.ds_done:
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
 
ds_flip         db 0
ds_base_x       dw 0
ds_curr_y       dw 0
 
; 16x16 BITMAP DATA TABLES (256 bytes each)
 
; --- SMALL MARIO: STANDING (pose = 0) ---
spr_mario_small_stand:
    db 0,0,0,0,0,4,4,4,4,4,0,0,0,0,0,0
    db 0,0,0,0,4,4,4,4,4,4,4,4,4,0,0,0
    db 0,0,0,0,6,6,6,43,43,8,43,0,0,0,0,0
    db 0,0,0,6,43,6,43,43,43,8,43,43,43,0,0,0
    db 0,0,0,6,43,6,6,43,43,43,6,43,43,43,0,0
    db 0,0,0,6,6,43,43,43,43,6,6,6,6,0,0,0
    db 0,0,0,0,0,43,43,43,43,43,43,43,0,0,0,0
    db 0,0,0,0,4,4,1,4,4,4,0,0,0,0,0,0
    db 0,0,0,4,4,4,1,4,4,1,4,4,4,0,0,0
    db 0,0,4,4,4,4,1,1,1,1,4,4,4,4,0,0
    db 0,0,43,43,4,1,14,1,1,14,1,4,43,43,0,0
    db 0,0,43,43,43,1,1,1,1,1,1,43,43,43,0,0
    db 0,0,43,43,1,1,1,1,1,1,1,1,43,43,0,0
    db 0,0,0,0,1,1,1,0,0,1,1,1,0,0,0,0
    db 0,0,0,6,6,6,0,0,0,0,6,6,6,0,0,0
    db 0,0,6,6,6,6,0,0,0,0,6,6,6,6,0,0
 
; --- SMALL MARIO: RUNNING STRIDE (pose = 1) ---
spr_mario_small_run:
    db 0,0,0,0,0,4,4,4,4,4,0,0,0,0,0,0
    db 0,0,0,0,4,4,4,4,4,4,4,4,4,0,0,0
    db 0,0,0,0,6,6,6,43,43,8,43,0,0,0,0,0
    db 0,0,0,6,43,6,43,43,43,8,43,43,43,0,0,0
    db 0,0,0,6,43,6,6,43,43,43,6,43,43,43,0,0
    db 0,0,0,6,6,43,43,43,43,6,6,6,6,0,0,0
    db 0,0,0,0,0,43,43,43,43,43,43,43,0,0,0,0
    db 0,0,0,4,4,4,1,4,4,1,4,4,0,0,0,0
    db 0,43,43,4,4,4,1,1,1,1,4,4,43,43,0,0
    db 0,43,43,0,1,1,1,14,1,1,1,0,43,43,0,0
    db 0,0,0,1,1,1,1,1,1,1,1,1,0,0,0,0
    db 0,0,1,1,1,1,0,0,0,1,1,1,1,0,0,0
    db 0,6,6,6,0,0,0,0,0,0,6,6,6,0,0,0
    db 0,6,6,0,0,0,0,0,0,0,0,6,6,6,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 
; --- SMALL MARIO: JUMPING (pose = 2) ---
spr_mario_small_jump:
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,43,43,43
    db 0,0,0,0,0,4,4,4,4,4,0,0,0,43,43,43
    db 0,0,0,0,4,4,4,4,4,4,4,4,4,4,4,0
    db 0,0,0,0,6,6,6,43,43,8,43,0,4,4,0,0
    db 0,0,0,6,43,6,43,43,43,8,43,43,43,0,0,0
    db 0,0,0,6,43,6,6,43,43,43,6,43,43,43,0,0
    db 0,0,0,6,6,43,43,43,43,6,6,6,6,0,0,0
    db 0,0,0,0,0,43,43,43,43,43,43,43,0,0,0,0
    db 0,4,4,4,4,4,1,4,4,4,1,4,0,0,0,0
    db 43,43,4,4,4,1,1,1,1,1,1,0,0,0,0,0
    db 43,43,0,1,1,1,14,1,1,14,1,1,0,0,0,0
    db 0,0,1,1,1,1,1,1,1,1,1,1,1,6,0,0
    db 0,6,1,1,1,1,1,1,1,1,1,1,1,6,0,0
    db 0,6,6,0,0,0,0,0,0,0,1,1,1,6,0,0
    db 0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 
; --- SUPER MARIO TOP HALF (16x16 upper head & chest) ---
spr_super_top:
    db 0,0,0,0,0,4,4,4,4,4,4,0,0,0,0,0
    db 0,0,0,0,4,4,4,4,4,4,4,4,4,4,0,0
    db 0,0,0,0,6,6,6,43,43,8,43,0,0,0,0,0
    db 0,0,0,6,43,6,43,43,43,8,43,43,43,0,0,0
    db 0,0,0,6,43,6,6,43,43,43,6,43,43,43,0,0
    db 0,0,0,6,6,43,43,43,43,6,6,6,6,0,0,0
    db 0,0,0,0,0,43,43,43,43,43,43,43,0,0,0,0
    db 0,0,0,0,4,4,4,1,4,4,4,0,0,0,0,0
    db 0,0,0,4,4,4,4,1,4,4,4,4,0,0,0,0
    db 0,0,4,4,4,4,4,1,1,4,4,4,4,0,0,0
    db 0,0,4,4,4,4,1,1,1,1,4,4,4,0,0,0
    db 0,0,43,43,4,4,1,1,1,1,4,4,43,43,0,0
    db 0,0,43,43,43,1,14,1,1,14,1,43,43,43,0,0
    db 0,0,43,43,43,1,1,1,1,1,1,43,43,43,0,0
    db 0,0,0,43,1,1,1,1,1,1,1,1,43,0,0,0
    db 0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0
 
; --- SUPER MARIO BOTTOM HALF: STANDING (16x16 legs & boots) ---
spr_super_bot_stand:
    db 0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0
    db 0,0,0,1,1,1,1,1,1,1,1,1,1,0,0,0
    db 0,0,0,1,1,1,1,0,0,1,1,1,1,0,0,0
    db 0,0,0,1,1,1,1,0,0,1,1,1,1,0,0,0
    db 0,0,0,1,1,1,0,0,0,0,1,1,1,0,0,0
    db 0,0,0,1,1,1,0,0,0,0,1,1,1,0,0,0
    db 0,0,0,1,1,1,0,0,0,0,1,1,1,0,0,0
    db 0,0,0,1,1,1,0,0,0,0,1,1,1,0,0,0
    db 0,0,0,1,1,1,0,0,0,0,1,1,1,0,0,0
    db 0,0,0,1,1,1,0,0,0,0,1,1,1,0,0,0
    db 0,0,0,6,6,6,0,0,0,0,6,6,6,0,0,0
    db 0,0,6,6,6,6,0,0,0,0,6,6,6,6,0,0
    db 0,0,6,6,6,6,0,0,0,0,6,6,6,6,0,0
    db 0,6,6,6,6,6,0,0,0,0,6,6,6,6,6,0
    db 0,6,6,6,6,6,0,0,0,0,6,6,6,6,6,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 
; --- SUPER MARIO BOTTOM HALF: RUNNING (16x16 legs & boots) ---
spr_super_bot_run:
    db 0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0
    db 0,0,0,1,1,1,1,1,1,1,1,1,1,0,0,0
    db 0,0,1,1,1,1,0,0,0,1,1,1,1,0,0,0
    db 0,0,1,1,1,0,0,0,0,0,1,1,1,1,0,0
    db 0,1,1,1,0,0,0,0,0,0,0,1,1,1,0,0
    db 0,1,1,0,0,0,0,0,0,0,0,0,1,1,0,0
    db 0,6,6,0,0,0,0,0,0,0,0,0,6,6,6,0
    db 6,6,6,0,0,0,0,0,0,0,0,0,6,6,6,6
    db 6,6,0,0,0,0,0,0,0,0,0,0,0,6,6,6
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 
; --- GOOMBA: WALKING (16x16) ---
spr_goomba_walk:
    db 0,0,0,0,0,0,6,6,6,6,0,0,0,0,0,0
    db 0,0,0,0,0,6,6,6,6,6,6,0,0,0,0,0
    db 0,0,0,0,6,6,6,6,6,6,6,6,0,0,0,0
    db 0,0,0,6,6,6,6,6,6,6,6,6,6,0,0,0
    db 0,0,6,6,8,6,6,6,6,6,6,8,6,6,0,0
    db 0,6,6,6,15,8,6,6,6,6,8,15,6,6,6,0
    db 0,6,6,6,15,8,6,6,6,6,8,15,6,6,6,0
    db 6,6,6,6,15,15,6,6,6,6,15,15,6,6,6,6
    db 6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6
    db 0,6,6,6,6,6,6,6,6,6,6,6,6,6,6,0
    db 0,0,0,0,43,43,43,43,43,43,43,43,0,0,0,0
    db 0,0,0,43,43,43,43,43,43,43,43,43,43,0,0,0
    db 0,0,0,43,43,43,43,43,43,43,43,43,43,0,0,0
    db 0,0,8,8,8,8,0,0,0,0,8,8,8,8,0,0
    db 0,8,8,8,8,8,0,0,0,0,8,8,8,8,8,0
    db 0,8,8,8,8,0,0,0,0,0,0,8,8,8,8,0
 
; --- GOOMBA: SQUASHED FLAT (16x16) ---
spr_goomba_flat:
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,6,6,6,6,6,6,6,6,6,6,6,6,0,0
    db 6,6,6,8,8,6,6,6,6,6,6,8,8,6,6,6
    db 6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6
    db 0,0,43,43,43,43,43,43,43,43,43,43,0,0,0,0
    db 0,8,8,8,8,0,0,0,0,0,0,8,8,8,8,0
    db 0,8,8,8,8,0,0,0,0,0,0,8,8,8,8,0
 
; --- KOOPA TROOPA: WALKING (16x16, faces right by default) ---
spr_koopa_walk:
    db 0,0,0,0,0,0,0,0,14,14,14,0,0,0,0,0
    db 0,0,0,0,0,0,0,14,14,15,8,14,0,0,0,0
    db 0,0,0,0,0,0,0,14,14,15,8,14,14,0,0,0
    db 0,0,0,0,2,2,2,0,14,14,14,14,14,0,0,0
    db 0,0,0,2,10,2,10,2,0,14,14,0,0,0,0,0
    db 0,0,2,10,2,10,2,10,2,14,0,0,0,0,0,0
    db 0,2,10,2,10,2,10,2,10,2,0,0,0,0,0,0
    db 0,2,2,10,2,10,2,10,2,2,0,0,0,0,0,0
    db 0,15,2,2,2,2,2,2,2,15,0,0,0,0,0,0
    db 0,15,15,15,15,15,15,15,15,15,0,0,0,0,0,0
    db 0,0,14,14,14,0,0,14,14,14,0,0,0,0,0,0
    db 0,0,14,14,0,0,0,0,14,14,0,0,0,0,0,0
    db 0,6,6,6,0,0,0,0,6,6,6,0,0,0,0,0
    db 6,6,6,6,0,0,0,0,6,6,6,6,0,0,0,0
    db 6,6,6,6,0,0,0,0,6,6,6,6,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 
; --- KOOPA SHELL (16x16) ---
spr_koopa_shell:
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,2,2,2,2,2,2,0,0,0,0,0
    db 0,0,0,2,2,10,2,10,2,10,2,2,2,0,0,0
    db 0,0,2,10,2,10,2,10,2,10,2,10,2,2,0,0
    db 0,2,10,2,10,2,10,2,10,2,10,2,10,2,2,0
    db 0,2,2,10,2,10,2,10,2,10,2,10,2,2,2,0
    db 2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2
    db 15,15,2,2,2,2,2,2,2,2,2,2,2,2,15,15
    db 0,15,15,15,15,15,15,15,15,15,15,15,15,15,15,0
    db 0,0,15,15,15,15,15,15,15,15,15,15,15,15,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 
; --- SUPER MUSHROOM POWER-UP (16x16) ---
spr_mushroom:
    db 0,0,0,0,0,0,4,4,4,4,0,0,0,0,0,0
    db 0,0,0,0,4,4,15,15,15,15,4,4,0,0,0,0
    db 0,0,0,4,4,15,15,15,15,15,15,4,4,0,0,0
    db 0,0,4,15,4,15,15,15,15,15,15,4,15,4,0,0
    db 0,4,15,15,4,4,15,15,15,15,4,4,15,15,4,0
    db 0,4,15,15,4,4,4,4,4,4,4,4,15,15,4,0
    db 4,4,15,4,4,4,4,4,4,4,4,4,4,15,4,4
    db 4,4,4,4,4,4,15,15,15,15,4,4,4,4,4,4
    db 4,4,4,4,4,15,15,15,15,15,15,4,4,4,4,4
    db 0,4,4,4,4,4,15,15,15,15,4,4,4,4,4,0
    db 0,0,0,0,43,43,43,43,43,43,43,43,0,0,0,0
    db 0,0,0,43,43,8,43,43,43,43,8,43,43,0,0,0
    db 0,0,0,43,43,8,43,43,43,43,8,43,43,0,0,0
    db 0,0,0,43,43,43,43,43,43,43,43,43,43,0,0,0
    db 0,0,0,0,43,43,43,43,43,43,43,43,0,0,0,0
    db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
 
; Name     : DrawMario
; Purpose  : draws Mario at his current position (mario_x, mario_y)
;            using form (0=Small, 1=Super), pose (0=stand, 1=run, 2=jump),
;            facing (0=right, 1=left), and invuln_timer blinking
; Inputs   : global variables mario_x, mario_y, form, pose, facing, invuln_timer, camera_x
; Outputs  : draws Small (16x16) or Super (16x32) Mario into [fb_seg]
; Changes  : none (all registers saved and restored)

DrawMario:
    push ax
    push bx
    push dx
    push si
 
    mov ax, [invuln_timer]
    cmp ax, 0
    je .calc_screen_pos
    test ax, 0004h
    jnz .dm_done
 
.calc_screen_pos:
    mov bx, [mario_x]
    sub bx, [camera_x]          
 
    mov dx, [mario_y]
    shr dx, 8                 
    mov al, [facing]          
    cmp byte [form], 0
    jne .draw_super
 
    sub dx, SMALL_H            
    mov si, spr_mario_small_stand
    cmp byte [pose], 1
    jne .chk_small_jump
    mov si, spr_mario_small_run
    jmp .render_small
.chk_small_jump:
    cmp byte [pose], 2
    jne .render_small
    mov si, spr_mario_small_jump
.render_small:
    call DrawSprite16
    jmp .dm_done
 
.draw_super:
    sub dx, SUPER_H             
    mov si, spr_super_top
    call DrawSprite16
 
    add dx, TILE_SIZE         
    mov si, spr_super_bot_stand
    cmp byte [pose], 0
    je .render_super_bot
    mov si, spr_super_bot_run
.render_super_bot:
    call DrawSprite16
 
.dm_done:
    pop si
    pop dx
    pop bx
    pop ax
    ret
 
; Name     : DrawEnemies
; Purpose  : loops through all 8 enemy slots and draws active ones
; Inputs   : global enemies table (MAX_ENEMIES x EN_SIZE) and camera_x
; Outputs  : draws Goombas, Koopas, and Shells into [fb_seg]
; Changes  : none (all registers saved and restored)

DrawEnemies:
    push ax
    push bx
    push cx
    push dx
    push si
    push di
 
    mov di, enemies            
    mov cx, MAX_ENEMIES         
 
.enemy_loop:
    mov al, [di + EN_TYPE]
    cmp al, ENEMY_NONE         
    je near .next_enemy
 
    mov bx, [di + EN_X]
    sub bx, [camera_x]
 
    mov dx, [di + EN_Y]
    sub dx, TILE_SIZE
 
    cmp al, ENEMY_GOOMBA
    je .draw_goomba
    cmp al, ENEMY_KOOPA
    je .draw_koopa
    cmp al, ENEMY_SHELL
    je .draw_shell
    cmp al, ENEMY_MUSHROOM
    je .draw_mushroom
    jmp .next_enemy
 
.draw_goomba:
    mov si, spr_goomba_walk
    cmp byte [di + EN_STATE], ENS_FLAT
    jne .render_goomba
    mov si, spr_goomba_flat
.render_goomba:
    xor al, al                
    call DrawSprite16
    jmp .next_enemy
 
.draw_koopa:
    mov si, spr_koopa_walk
    mov al, [di + EN_DIR]      
    call DrawSprite16
    jmp .next_enemy
 
.draw_mushroom:
    mov si, spr_mushroom
    xor al, al
    call DrawSprite16
    jmp .next_enemy
.draw_shell:
    mov si, spr_koopa_shell
    xor al, al
    call DrawSprite16
 
.next_enemy:
    add di, EN_SIZE             
    loop .enemy_loop
 
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
 
; Name     : EraseMarioTrail
; Purpose  : fast background restore that redraws only the 2x3
;            map tiles overlapping Mario's previous frame so we
;            don't have to redraw all 231 tiles every frame
; Inputs   : prev_mario_x, prev_mario_y, prev_camera_x, map_working
; Outputs  : redraws the 6 tiles around Mario's old position
; Changes  : none (all registers including BP are preserved)

EraseMarioTrail:
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push bp
 
    mov cx, [prev_mario_x]
    shr cx, 4                      
    mov di, [prev_mario_y]
    sub di, SUPER_H                
    shr di, 4                     
    cmp di, 1
    jge .emt_row_ok
    mov di, 1                     
 
.emt_row_ok:
    mov bp, 3                      
.emt_row_loop:
    cmp di, MAP_ROWS
    jge .emt_done
 
    mov dx, di
    shl dx, 4
 
    push cx
    mov ah, 2                      
.emt_col_loop:
    cmp cx, MAP_COLS
    jge .emt_next_row
 
    mov bx, cx
    shl bx, 4
    sub bx, [prev_camera_x]
 
    push ax
    mov ax, di
    mov si, ax
    shl si, 6                     
    shl ax, 2                     
    sub si, ax                     
    add si, cx                     
    mov al, [map_working + si]
    call DrawTile
    pop ax
 
    inc cx
    dec ah
    jnz .emt_col_loop
 
.emt_next_row:
    pop cx
    inc di
    dec bp
    jnz .emt_row_loop
 
.emt_done:
    pop bp
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
 
; Name     : EraseEnemies
; Purpose  : restores the 2x2 map tiles behind each visible
;            enemy before they move so they leave no trails

EraseEnemies:
    push ax
    push bx
    push cx
    push dx
    push si
    push di
 
    mov si, enemies
    mov cx, MAX_ENEMIES
.ee_loop:
    cmp byte [si + EN_TYPE], ENEMY_NONE
    je near .ee_next
 
    mov ax, [si + EN_X]
    sub ax, [camera_x]
    cmp ax, -16
    jle near .ee_next
    cmp ax, SCREEN_W
    jge near .ee_next
 
    push cx
    push si
    mov bx, [si + EN_X]
    sub bx, 8                   ; cover the previous position of fast shells
    jns .ee_x_ok
    xor bx, bx
.ee_x_ok:
    shr bx, 4
    mov di, [si + EN_Y]
    sub di, 16
    shr di, 4                   
    cmp di, 1
    jge .ee_row_ok
    mov di, 1
.ee_row_ok:
    mov ch, 2                  
.ee_r:
    cmp di, MAP_ROWS
    jge .ee_end_tile
    mov dx, di
    shl dx, 4                  
 
    push bx
    mov cl, 3                  
.ee_c:
    cmp bx, MAP_COLS
    jge .ee_next_r
 
    ; tile index = row * 60 + col
    mov ax, di
    mov si, ax
    shl si, 6
    shl ax, 2
    sub si, ax
    add si, bx
    mov al, [map_working + si]
 
    push bx
    shl bx, 4
    sub bx, [prev_camera_x]     
    call DrawTile
    pop bx
 
    inc bx
    dec cl
    jnz .ee_c
.ee_next_r:
    pop bx
    inc di
    dec ch
    jnz .ee_r
 
.ee_end_tile:
    pop si
    pop cx
 
.ee_next:
    add si, EN_SIZE
    dec cx
    jnz near .ee_loop
 
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
