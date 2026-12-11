; Name     : CheckMarioEnemyCollisions
; Purpose  : handles stomps, Koopa shell kicks, and enemy side hits.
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

    ; Squished Goombas cannot hurt or be stomped again.
    cmp byte [si + EN_TYPE], ENEMY_GOOMBA
    jne .check_overlap
    cmp byte [si + EN_STATE], ENS_FLAT
    je near .next_col

.check_overlap:
    mov ax, [mario_x]
    sub ax, [si + EN_X]
    ; Mario hitbox is X+2..X+13; enemy hitbox is X..X+15.
    cmp ax, 14
    jge near .next_col
    cmp ax, -13
    jle near .next_col

    ; A freshly kicked or stomped shell must not hit Mario immediately.
    cmp byte [si + EN_TYPE], ENEMY_SHELL
    jne .check_vertical
    cmp word [si + EN_VY], 0
    jne near .next_col

.check_vertical:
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
    je .check_head
    sub ax, TILE_SIZE
.check_head:
    cmp ax, bx
    jg near .next_col

    ; Touching a mushroom collects it: Small becomes Super, +1000 points.
    cmp byte [si + EN_TYPE], ENEMY_MUSHROOM
    jne .not_mushroom
    mov byte [si + EN_TYPE], ENEMY_NONE
    mov byte [form], 1
    mov byte [hp], MAX_HP
    mov byte [need_redraw], 1       ; redraw so the collected mushroom disappears
    push si
    mov si, sfx_powerup
    call PlaySound
    pop si
    mov ax, PTS_MUSHROOM
    xor dx, dx
    call AddScore
    jmp near .next_col
.not_mushroom:
    ; A downward landing on an enemy or shell is a stomp.
    cmp word [mario_vy], 0
    jg .check_stomp_height
    jmp near .side_contact
.check_stomp_height:
    mov ax, bx
    sub ax, 6
    cmp dx, ax
    jle .do_stomp
    jmp near .side_contact
.do_stomp:

    cmp byte [si + EN_TYPE], ENEMY_GOOMBA
    je .stomp_goomba
    cmp byte [si + EN_TYPE], ENEMY_KOOPA
    je .stomp_koopa
    cmp byte [si + EN_TYPE], ENEMY_SHELL
    je .stomp_shell
    jmp .next_col

.stomp_goomba:
    mov byte [si + EN_STATE], ENS_FLAT
    mov word [si + EN_SPEED], 0
    mov byte [si + EN_TIMER], 0
    mov word [si + EN_VY], FLAT_FRAMES
    jmp .finish_stomp

.stomp_koopa:
    ; Koopa becomes a stationary shell instead of disappearing.
    mov byte [si + EN_TYPE], ENEMY_SHELL
    mov byte [si + EN_STATE], ENS_SHELL_STILL
    mov word [si + EN_SPEED], 0
    mov byte [si + EN_TIMER], 0
    mov word [si + EN_VY], 0
    jmp .finish_stomp

.stomp_shell:
    ; Jumping on a still shell kicks it away (+400, no stomp chain);
    ; jumping on a moving shell stops it.
    cmp byte [si + EN_STATE], ENS_SHELL_STILL
    jne .stop_sliding_shell
    mov word [mario_vy], STOMP_BOUNCE
    mov byte [on_ground], 0
    mov byte [pose], 2
    jmp near .side_contact
.stop_sliding_shell:
    mov byte [si + EN_STATE], ENS_SHELL_STILL
    mov word [si + EN_SPEED], 0
    mov byte [si + EN_TIMER], 0
    mov word [si + EN_VY], KICK_GRACE

.finish_stomp:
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
    jmp near .next_col

.side_contact:
    ; Touching a stationary shell kicks it away from Mario.
    cmp byte [si + EN_TYPE], ENEMY_SHELL
    jne .hurt_mario
    cmp byte [si + EN_STATE], ENS_SHELL_STILL
    jne .hurt_mario

    mov ax, [mario_x]
    cmp ax, [si + EN_X]
    jae .kick_left
    mov byte [si + EN_DIR], 0
    jmp .kick_shell
.kick_left:
    mov byte [si + EN_DIR], 1
.kick_shell:
    mov byte [si + EN_STATE], ENS_SHELL_SLIDE
    mov word [si + EN_SPEED], SHELL_SPEED
    mov byte [si + EN_TIMER], 0
    mov word [si + EN_VY], KICK_GRACE
    mov ax, PTS_KICK
    xor dx, dx
    call AddScore
    push si
    mov si, sfx_stomp
    call PlaySound
    pop si
    jmp near .next_col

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
