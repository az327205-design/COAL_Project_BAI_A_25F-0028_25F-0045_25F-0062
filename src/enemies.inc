; Enemy spawn positions are world coordinates. Each entry is:
; type, X, Y (bottom of the 16x16 enemy sprite).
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
; Purpose  : clears the enemy table and spawns the level enemies
InitEnemies:
    push ax
    push bx
    push cx
    push dx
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

    ; Reject spawns inside a solid tile or above a gap.
    mov bx, [di + EN_X]
    inc bx
    mov dx, [di + EN_Y]
    sub dx, 8
    call CheckPixelSolid
    jc .skip_spawn

    mov bx, [di + EN_X]
    add bx, 14
    mov dx, [di + EN_Y]
    sub dx, 8
    call CheckPixelSolid
    jc .skip_spawn

    mov bx, [di + EN_X]
    add bx, 8
    mov dx, [di + EN_Y]
    add dx, 2
    call CheckPixelSolid
    jnc .skip_spawn

    cmp byte [di + EN_TYPE], ENEMY_KOOPA
    je .set_koopa_speed
    mov word [di + EN_SPEED], GOOMBA_SPEED
    jmp .set_direction
.set_koopa_speed:
    mov word [di + EN_SPEED], KOOPA_SPEED
.set_direction:
    mov byte [di + EN_DIR], 1
    mov byte [di + EN_TIMER], 0
    mov word [di + EN_VY], 0
    jmp .next_spawn

.skip_spawn:
    mov byte [di + EN_TYPE], ENEMY_NONE
.next_spawn:
    add si, 5
    add di, EN_SIZE
    loop .spawn_loop

    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret

; Name     : UpdateEnemies
; Purpose  : updates walking enemies, squished Goombas and Koopa shells.
; EN_TIMER stores the 8.8 movement fraction. EN_VY is used as the
; short state timer for a squished Goomba.
UpdateEnemies:
    push ax
    push bx
    push cx
    push dx
    push si
    push di

    cmp byte [game_state], STATE_PLAYING
    jne near .ue_done

    mov si, enemies
    mov cx, MAX_ENEMIES
.enemy_loop:
    cmp byte [si + EN_TYPE], ENEMY_NONE
    je near .next_enemy

    ; Shell grace timer also runs while the shell is stationary.
    cmp byte [si + EN_TYPE], ENEMY_SHELL
    jne .check_flat_goomba
    cmp word [si + EN_VY], 0
    je .check_flat_goomba
    dec word [si + EN_VY]

.check_flat_goomba:
    ; A squished Goomba remains visible for a short time, then disappears.
    cmp byte [si + EN_TYPE], ENEMY_GOOMBA
    jne .check_shell
    cmp byte [si + EN_STATE], ENS_FLAT
    jne .check_shell
    cmp word [si + EN_VY], 0
    jne .flat_timer_active
    jmp near .remove_enemy
.flat_timer_active:
    dec word [si + EN_VY]
    jmp near .next_enemy

.check_shell:
    cmp byte [si + EN_TYPE], ENEMY_MUSHROOM
    je near .update_mushroom
    cmp byte [si + EN_TYPE], ENEMY_SHELL
    jne near .check_visibility
    cmp byte [si + EN_STATE], ENS_SHELL_STILL
    je near .next_enemy

.check_visibility:
    mov ax, [si + EN_X]
    mov bx, [camera_x]
    sub bx, LEFT_BEHIND
    cmp ax, bx
    jl near .remove_enemy
    mov bx, [camera_x]
    add bx, SCREEN_W + 48
    cmp ax, bx
    jg near .next_enemy

    ; Add the 8.8 speed fraction and obtain this frame's whole-pixel step.
    mov ax, [si + EN_SPEED]
    add [si + EN_TIMER], al
    mov al, ah
    mov ah, 0
    adc ax, 0
    test ax, ax
    jz near .after_move

    cmp byte [si + EN_DIR], 1
    jne .move_right

.move_left:
    mov di, [si + EN_X]             ; remember position in case a wall blocks movement
    sub [si + EN_X], ax
    mov bx, [si + EN_X]
    cmp bx, 2
    jle .left_blocked
    dec bx
    mov dx, [si + EN_Y]
    sub dx, 8
    call CheckPixelSolid
    jc .left_blocked
    mov bx, [si + EN_X]
    dec bx
    mov dx, [si + EN_Y]
    add dx, 2
    call CheckPixelSolid
    jnc .left_blocked
    jmp .after_move
.left_blocked:
    mov [si + EN_X], di             ; do not leave the enemy inside the wall
    mov byte [si + EN_DIR], 0       ; bounce (shells too) instead of stopping
    jmp .after_move

.move_right:
    mov di, [si + EN_X]             ; remember position in case a wall blocks movement
    add [si + EN_X], ax
    mov bx, [si + EN_X]
    add bx, 15
    cmp bx, LEVEL_W_PX - 2
    jge .right_blocked
    mov bx, [si + EN_X]
    add bx, 16
    mov dx, [si + EN_Y]
    sub dx, 8
    call CheckPixelSolid
    jc .right_blocked
    mov bx, [si + EN_X]
    add bx, 16
    mov dx, [si + EN_Y]
    add dx, 2
    call CheckPixelSolid
    jnc .right_blocked
    jmp .after_move
.right_blocked:
    mov [si + EN_X], di             ; do not leave the enemy inside the wall
    mov byte [si + EN_DIR], 1       ; bounce (shells too) instead of stopping
    jmp .after_move

.after_move:
    cmp byte [si + EN_TYPE], ENEMY_SHELL
    jne near .next_enemy
    cmp byte [si + EN_STATE], ENS_SHELL_SLIDE
    jne near .next_enemy
    call ShellHitEnemies
    jmp near .next_enemy

.update_mushroom:
    ; Mushroom: walks 1 pixel per frame, turns at walls, falls off edges.
    mov ax, [si + EN_X]
    mov bx, [camera_x]
    sub bx, LEFT_BEHIND
    cmp ax, bx
    jl near .remove_enemy
    mov bx, [camera_x]
    add bx, SCREEN_W + 48
    cmp ax, bx
    jg near .next_enemy
    mov di, [si + EN_X]
    cmp byte [si + EN_DIR], 1
    je .mu_left
    inc word [si + EN_X]
    mov bx, [si + EN_X]
    add bx, 16
    jmp .mu_wall
.mu_left:
    dec word [si + EN_X]
    mov bx, [si + EN_X]
    dec bx
.mu_wall:
    mov dx, [si + EN_Y]
    sub dx, 8
    call CheckPixelSolid
    jnc .mu_gravity
    mov [si + EN_X], di             ; blocked: undo the step and turn around
    xor byte [si + EN_DIR], 1
.mu_gravity:
    push cx
    mov cx, 3                       ; fall up to 3 pixels per frame
.mu_fall:
    mov bx, [si + EN_X]
    add bx, 8
    mov dx, [si + EN_Y]
    inc dx
    call CheckPixelSolid
    jc .mu_land
    inc word [si + EN_Y]
    loop .mu_fall
.mu_land:
    pop cx
    cmp word [si + EN_Y], PIT_Y
    jl near .next_enemy
.remove_enemy:
    mov byte [si + EN_TYPE], ENEMY_NONE

.next_enemy:
    add si, EN_SIZE
    dec cx
    jnz near .enemy_loop

.ue_done:
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret

; Name     : ShellHitEnemies
; Purpose  : a moving Koopa shell defeats any other active enemy it touches.
; Input    : SI points to the moving shell record.
ShellHitEnemies:
    push ax
    push bx
    push cx
    push dx
    push di

    mov di, enemies
    mov cx, MAX_ENEMIES
.she_loop:
    cmp di, si
    je .she_next
    cmp byte [di + EN_TYPE], ENEMY_GOOMBA
    je .check_overlap
    cmp byte [di + EN_TYPE], ENEMY_KOOPA
    jne .she_next
.check_overlap:
    mov ax, [si + EN_X]
    sub ax, [di + EN_X]
    cmp ax, 16
    jge .she_next
    cmp ax, -16
    jle .she_next
    ; Enemies must overlap vertically too (all are 16px high).
    mov ax, [si + EN_Y]
    sub ax, [di + EN_Y]
    cmp ax, 16
    jge .she_next
    cmp ax, -16
    jle .she_next
    mov byte [di + EN_TYPE], ENEMY_NONE
    mov ax, PTS_SHELL_KILL
    xor dx, dx
    call AddScore
.she_next:
    add di, EN_SIZE
    dec cx
    jnz .she_loop

    pop di
    pop dx
    pop cx
    pop bx
    pop ax
    ret
