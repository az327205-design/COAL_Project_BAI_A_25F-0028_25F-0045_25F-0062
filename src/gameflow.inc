GameMain:
    mov ax, cs
    add ax, 1000h
    mov [fb_seg], ax
 
    call SetVideoMode
    call InstallHandlers
    call InitUI
    call ResetLevel
 
    mov byte [game_state], STATE_TITLE
    mov byte [hud_dirty], 1
    call UpdateTimerAndHUD
    call RenderLevel
    call DrawEnemies
    call DrawMario
    call DrawStateBanner
    call FlipFullBuffer
 
.game_loop:
    call WaitNextFrame
    call UpdateSound
    call CheckPause

    ; Esc: on the title and Level Complete screens it quits to DOS; anywhere
    ; else (playing, paused, game over) it returns to the title. Handled on the press edge.
    mov al, SC_ESC
    call IsKeyDown
    jz .esc_up
    cmp byte [esc_was_down], 1
    je .after_esc
    mov byte [esc_was_down], 1
    cmp byte [game_state], STATE_TITLE
    je near .exit_game
    cmp byte [game_state], STATE_WIN       ; Level Complete screen says
    je near .exit_game                     ; "PRESS ESC TO EXIT"
    call GoToTitle
    jmp .game_loop
.esc_up:
    mov byte [esc_was_down], 0
.after_esc:

    cmp byte [game_state], STATE_PAUSED
    je near .game_loop
 
    cmp byte [game_state], STATE_PLAYING
    je .active_frame
    call HandleNonPlayingState
    jmp .game_loop
 
.active_frame:
    mov ax, [mario_x]
    mov [prev_mario_x], ax
    mov ax, [mario_y]
    shr ax, 8
    mov [prev_mario_y], ax
    mov ax, [camera_x]
    mov [prev_camera_x], ax
 
    call UpdateMarioPhysics
    call UpdateEnemies
    call CheckMarioEnemyCollisions
    call CheckFlagpoleWin
    call UpdateTimerAndHUD
 
    cmp byte [game_state], STATE_PLAYING
    je .erase_sprites
    mov byte [hud_dirty], 1
 
.erase_sprites:
    call EraseMarioTrail
    call EraseEnemies
 
    cmp byte [need_redraw], 1
    jne .check_scroll
    mov byte [need_redraw], 0
    call RenderLevel
    jmp .draw_all
 
.check_scroll:
    mov cx, [camera_x]
    sub cx, [prev_camera_x]
    jle .draw_all
    call ScrollScreenLeft
 
.draw_all:
    call DrawEnemies
    call DrawMario
 
    call WaitVRetrace
 
    cmp byte [hud_dirty], 1
    jne .fast_flip
    mov byte [hud_dirty], 0
    call FlipFullBuffer
    jmp .game_loop
 
.fast_flip:
    call FlipBackBuffer
    jmp .game_loop
 
.exit_game:
    call RestoreHandlers
    call StopSound
    call SetTextMode
    mov ax, 4C00h
    int 21h
