; ---- hero (Mario) ----
mario_x         dw START_X
mario_x_sub     db 0
mario_y         dw START_Y*256
mario_vx        dw 0
mario_vy        dw 0
facing          db 0
on_ground       db 0
form            db 0
hp              db 1
invuln_timer    dw 0
stomp_chain     db 0
pose            db 0
 
; ---- camera & fast-redraw state ----
camera_x        dw 0
prev_camera_x   dw 0
need_redraw     db 1
prev_mario_x    dw START_X
prev_mario_y    dw START_Y
 
; ---- score and status ----
score_lo        dw 0
score_hi        dw 0
coins           db 0
lives           db START_LIVES
 
; ---- clock ----
time_left       dw LEVEL_TIME
tick_count      dw 0
last_tick       dw 0
sec_ticks       db 0
 
; ---- keys ----
key_state       times 128 db 0
key_extended    db 0
 
; ---- saved interrupt vectors ----
old_int09       dd 0
old_int08       dd 0
 
; ---- game control ----
game_state      db STATE_TITLE
fb_seg          dw 0
menu_choice     db 0
win_timer       dw 0
death_timer     dw 0
 
; ---- enemies ----
enemies         times MAX_ENEMIES*EN_SIZE db 0
 
; ---- score tables ----
stomp_points    dw 100, 200, 400, 500, 800, 1000, 2000, 4000, 5000, 8000
flag_points     dw 5000, 2000, 800, 400, 100
flag_zone       db 0,0,0,0,1,2,3,3,4,4,4,4
