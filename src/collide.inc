; Name     : CheckMarioEnemyCollisions
; Purpose  : checks overlap between Mario and active enemies:
;            - Stomping from above defeats enemy & bounces Mario
;            - Side hit shrinks Super Mario or kills Small Mario

CheckMarioEnemyCollisions:
    push ax
    push bx
    push cx
    push dx
    push si
 
    cmp byte [game_state], STATE_PLAYING
    jne near .cmec_done
 
    cmp word [invuln_timer], 0
    je .scan_enemies
    dec word [invuln_timer]
 
.scan_enemies:
    mov si, enemies
    mov cx, MAX_ENEMIES
.col_loop:
    cmp byte [si + EN_TYPE], ENEMY_NONE
    je near .next_col
 
    mov ax, [mario_x]
    sub ax, [si + EN_X]
    cmp ax, 12
    jge near .next_col
    cmp ax, -12
    jle near .next_col

    mov dx, [mario_y]
    shr dx, 8             
    mov bx, [si + EN_Y]       

    mov ax, bx
    sub ax, 14
    cmp dx, ax
    jl near .next_col

    mov ax, dx
    sub ax, SMALL_H
    cmp byte [form], 0
    je .chk_head
    sub ax, TILE_SIZE
.chk_head:
    cmp ax, bx
    jg near .next_col

    cmp word [mario_vy], 0
    jle .hurt_mario        
    mov ax, bx
    sub ax, 6              
    cmp dx, ax
    jg .hurt_mario              

    mov byte [si + EN_TYPE], ENEMY_NONE
    mov word [mario_vy], STOMP_BOUNCE
    mov byte [on_ground], 0
    mov byte [pose], 2
    push si
    mov si, sfx_stomp
    call PlaySound
    pop si

    push bx
    mov bl, [stomp_chain]
    cmp bl, STOMP_MAX - 1
    jbe .stomp_idx_ok
    mov bl, STOMP_MAX - 1
.stomp_idx_ok:
    xor bh, bh
    shl bx, 1
    mov ax, [stomp_points + bx]
    xor dx, dx
    call AddScore
    inc byte [stomp_chain]
    pop bx
    jmp .next_col
 
.hurt_mario:
    cmp word [invuln_timer], 0
    jne .next_col

    cmp byte [form], 0
    je .fatal_hit
    mov byte [form], 0
    mov byte [hp], 1
    mov word [invuln_timer], INVULN_FRAMES
    push si
    mov si, sfx_hurt
    call PlaySound
    pop si
    jmp .next_col
 
.fatal_hit:
    call KillMario
    jmp .cmec_done
 
.next_col:
    add si, EN_SIZE
    dec cx
    jnz near .col_loop
 
.cmec_done:
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret
 

; Name     : CheckFlagpoleWin
; Purpose  : checks if Mario reached the flagpole (TILE_FLAG)
;            and sets game_state = STATE_WIN

CheckFlagpoleWin:
    push ax
    push bx
    push dx
    push si
 
    cmp byte [game_state], STATE_PLAYING
    jne .cfw_done
 
    mov bx, [mario_x]
    add bx, 8          
    mov dx, [mario_y]
    shr dx, 8
    sub dx, 8            
 
    shr bx, 4                
    shr dx, 4            
    cmp bx, MAP_COLS
    jge .cfw_done
    cmp dx, MAP_ROWS
    jge .cfw_done
 
    call MapIndex              
 
    cmp byte [map_working + bx], TILE_FLAG
    jne .cfw_done

    mov ax, 2000
    xor dx, dx
    call AddScore
    mov si, sfx_win
    call PlaySound
    call AddTimeBonus
    mov byte [game_state], STATE_WIN
 
.cfw_done:
    pop si
    pop dx
    pop bx
    pop ax
    ret
