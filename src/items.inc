; Name     : AddScore
; Purpose  : adds 32-bit unsigned DX:AX to Mario's score and
;            caps the total at 999,999 (000F:423Fh)
; Inputs   : DX:AX = points to add
; Outputs  : updates score_lo and score_hi
; Changes  : none

AddScore:
    add [score_lo], ax            
    adc [score_hi], dx          
    cmp word [score_hi], MAX_SCORE_HI 
    jb .score_ok                  
    ja .cap_score               
    cmp word [score_lo], MAX_SCORE_LO 
    jbe .score_ok
.cap_score:
    mov word [score_hi], MAX_SCORE_HI ; clamp score to 999,999
    mov word [score_lo], MAX_SCORE_LO
.score_ok:
    ret
 

; Name     : AddCoinAndScore
; Purpose  : adds 1 coin (awards 1-UP at 100 coins) and 200 points
; Inputs   : none
; Outputs  : updates coins, lives, and score_lo:score_hi
; Changes  : none

AddCoinAndScore:
    push ax
    push dx
    push si
    mov si, sfx_coin
    call PlaySound
    pop si
    inc byte [coins]                ; add 1 coin
    cmp byte [coins], COINS_FOR_LIFE ; did we reach 100 coins?
    jl .coin_pts                    ; not yet -> award 200 points
    mov byte [coins], 0             ; reset coin counter back to 0
    cmp byte [lives], MAX_LIVES     ; cap lives at 99
    jge .coin_pts
    inc byte [lives]                ; award 1 extra life!
.coin_pts:
    mov ax, PTS_COIN                ; 200 points per coin
    xor dx, dx
    call AddScore
    pop dx
    pop ax
    ret
 

; Name     : HandleBlockBump
; Purpose  : reacts when Mario's head hits a tile from below:
;            - ? Coin block -> turns empty & awards coin/score
;            - ? Mushroom block -> turns empty & powers up Mario
;            - Brick block -> shatters into sky if Super Mario
; Inputs   : BX = world X of Mario's head, DX = world Y of tile
; Outputs  : updates map_working, form/hp, coins, score, need_redraw
; Changes  : none

HandleBlockBump:
    push ax
    push bx
    push dx
    mov [bump_x], bx                ; remember the bumped position for SpawnMushroom
    mov [bump_y], dx
 
    shr bx, 4                       ; col = BX / 16
    shr dx, 4                       ; row = DX / 16
    call MapIndex                   ; BX = row * 60 + col
 
    mov al, [map_working + bx]      ; check what kind of block Mario bumped
    cmp al, TILE_QCOIN
    je .hit_qcoin
    cmp al, TILE_QMUSH
    je .hit_qmush
    cmp al, TILE_BRICK
    je .hit_brick
    jmp .hbb_done
 
.hit_qcoin:
    mov byte [map_working + bx], TILE_EMPTY
    mov byte [need_redraw], 1       ; redraw so ?-block turns into empty block
    call AddCoinAndScore
    jmp .hbb_done
 
.hit_qmush:
    mov byte [map_working + bx], TILE_EMPTY
    mov byte [need_redraw], 1       ; redraw so ?-block turns into empty block
    call SpawnMushroom              ; the mushroom appears on top of the block
    jmp .hbb_done
.hit_brick:
    cmp byte [form], 0
    je .hbb_done
    mov byte [map_working + bx], TILE_SKY ; remove broken brick
    mov byte [need_redraw], 1       ; redraw so broken brick disappears
    mov ax, PTS_BRICK               ; +50 points
    xor dx, dx
    call AddScore
 
.hbb_done:
    pop dx
    pop bx
    pop ax
    ret


bump_x dw 0
bump_y dw 0


; Name     : SpawnMushroom
; Purpose  : puts a mushroom on top of the block Mario just hit. It uses a
;            free record in the enemy table (type ENEMY_MUSHROOM); it walks,
;            falls off edges and is collected in CheckMarioEnemyCollisions.
;            If the table is full Mario is powered up immediately instead.
; Inputs   : [bump_x], [bump_y] = position of the bumped block
; Outputs  : new mushroom record, or form/hp set to Super
; Changes  : none

SpawnMushroom:
    push ax
    push cx
    push si

    mov si, enemies
    mov cx, MAX_ENEMIES
.sm_find:
    cmp byte [si + EN_TYPE], ENEMY_NONE
    je .sm_found
    add si, EN_SIZE
    loop .sm_find

    mov byte [form], 1
    mov byte [hp], MAX_HP
    jmp .sm_done

.sm_found:
    mov byte [si + EN_TYPE], ENEMY_MUSHROOM
    mov byte [si + EN_STATE], ENS_WALK
    mov ax, [bump_x]
    and ax, 0FFF0h
    mov [si + EN_X], ax             ; column of the block
    mov ax, [bump_y]
    and ax, 0FFF0h
    mov [si + EN_Y], ax             ; feet on the top edge of the block
    mov word [si + EN_SPEED], 0
    mov byte [si + EN_DIR], 0       ; walks right
    mov byte [si + EN_TIMER], 0
    mov word [si + EN_VY], 0

.sm_done:
    pop si
    pop cx
    pop ax
    ret
