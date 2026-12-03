enemy_spawn_table:
    db ENEMY_GOOMBA
    dw 240, 160                 
    db ENEMY_GOOMBA
    dw 380, 160                 
    db ENEMY_KOOPA
    dw 520, 160                 
    db ENEMY_GOOMBA
    dw 620, 160                
    db ENEMY_KOOPA
    dw 760, 160               
ENEMY_SPAWN_COUNT EQU 5
 
; Name     : InitEnemies
; Purpose  : clears the enemy table and spawns all level enemies
;            in ENS_WALK state moving left

InitEnemies:
    push ax
    push bx
    push cx
    push si
    push di
 
    mov di, enemies
    mov cx, MAX_ENEMIES * EN_SIZE
    xor al, al
.clear_loop:
    mov [di], al
    inc di
    loop .clear_loop
 
    mov si, enemy_spawn_table
    mov di, enemies
    mov cx, ENEMY_SPAWN_COUNT
.spawn_loop:
    mov al, [si]               
    mov [di + EN_TYPE], al
    mov byte [di + EN_STATE], ENS_WALK
    mov ax, [si + 1]            
    mov [di + EN_X], ax
    mov ax, [si + 3]            
    mov [di + EN_Y], ax
 
    ; Set walking speed based on enemy type
    cmp byte [di + EN_TYPE], ENEMY_KOOPA
    je .set_koopa_spd
    mov word [di + EN_SPEED], GOOMBA_SPEED
    jmp .dir_init
.set_koopa_spd:
    mov word [di + EN_SPEED], KOOPA_SPEED
 
.dir_init:
    mov byte [di + EN_DIR], 1  
    mov byte [di + EN_TIMER], 0
    mov word [di + EN_VY], 0
 
    add si, 5
    add di, EN_SIZE
    loop .spawn_loop
 
    pop di
    pop si
    pop cx
    pop bx
    pop ax
    ret
 
; Name     : UpdateEnemies
; Purpose  : moves active enemies sideways, turns them around at
;            walls or pit edges, and deactivates off-screen ones

UpdateEnemies:
    push ax
    push bx
    push cx
    push dx
    push si
 
    cmp byte [game_state], STATE_PLAYING
    jne near .ue_done
 
    mov si, enemies
    mov cx, MAX_ENEMIES
.enemy_loop:
    cmp byte [si + EN_TYPE], ENEMY_NONE
    je near .next_enemy
 
    mov ax, [si + EN_X]
    mov bx, [camera_x]
    sub bx, LEFT_BEHIND
    cmp ax, bx
    jl near .despawn_enemy     
 
    mov bx, [camera_x]
    add bx, SCREEN_W + 48
    cmp ax, bx
    jg near .next_enemy        
 
    mov ax, [si + EN_SPEED]
    add [si + EN_TIMER], al   
    mov al, ah
    xor ah, ah
    adc ax, 0                  
    cmp ax, 0
    je near .next_enemy
 
    cmp byte [si + EN_DIR], 1
    jne .move_right

    sub [si + EN_X], ax
    mov bx, [si + EN_X]
    cmp bx, 2
    jle .turn_right             

    mov dx, [si + EN_Y]
    sub dx, 4
    call CheckPixelSolid
    jc .turn_right              
 
    mov dx, [si + EN_Y]
    add dx, 2
    call CheckPixelSolid
    jnc .turn_right            
    jmp .next_enemy
 
.turn_right:
    mov byte [si + EN_DIR], 0
    jmp .next_enemy
 
.move_right:

    add [si + EN_X], ax
    mov bx, [si + EN_X]
    add bx, 15                 
    cmp bx, LEVEL_W_PX - 2
    jge .turn_left
 
    mov dx, [si + EN_Y]
    sub dx, 4
    call CheckPixelSolid
    jc .turn_left              

    mov dx, [si + EN_Y]
    add dx, 2
    call CheckPixelSolid
    jnc .turn_left             
    jmp .next_enemy
 
.turn_left:
    mov byte [si + EN_DIR], 1
    jmp .next_enemy
 
.despawn_enemy:
    mov byte [si + EN_TYPE], ENEMY_NONE
 
.next_enemy:
    add si, EN_SIZE
    dec cx
    jnz near .enemy_loop
 
.ue_done:
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
