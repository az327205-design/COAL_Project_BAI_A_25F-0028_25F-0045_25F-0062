 ; ---- screen and level ----
VIDEO_SEG       EQU 0A000h    
SCREEN_W        EQU 320     
SCREEN_H        EQU 200       
TILE_SIZE       EQU 16         
HUD_HEIGHT      EQU 16         
VISIBLE_H       EQU 192     
VISIBLE_COLS    EQU 20        
MAP_COLS        EQU 60       
MAP_ROWS        EQU 12       
LEVEL_W_PX      EQU 960      
CAMERA_MAX      EQU 640        
CAMERA_FOLLOW_X EQU 160        
START_X         EQU 32        
START_Y         EQU 10*TILE_SIZE
PIT_Y           EQU 192      
LEFT_BEHIND     EQU 32         
ACTIVATE_DIST   EQU 16       
 
; ---- sprite sizes ----
SMALL_H         EQU 16        
SUPER_H         EQU 32         
HIT_W           EQU 12        
 
; ---- tile codes ----
TILE_SKY        EQU 0
TILE_GROUND     EQU 1
TILE_BRICK      EQU 2
TILE_QCOIN      EQU 3
TILE_QMUSH      EQU 4
TILE_EMPTY      EQU 5
TILE_PIPE_TL    EQU 6
TILE_PIPE_TR    EQU 7
TILE_PIPE_BL    EQU 8
TILE_PIPE_BR    EQU 9
TILE_STAIR      EQU 10
TILE_COIN       EQU 11
TILE_FLAG       EQU 12
 
; ---- colours ----
COL_SKY         EQU 9
COL_GROUND      EQU 6
COL_BRICK       EQU 4
COL_PIPE        EQU 2
COL_HERO        EQU 12
COL_ENEMY       EQU 5
COL_TEXT        EQU 15
COL_HUD         EQU 1
 
; ---- keyboard scan codes ----
SC_ESC          EQU 01h
SC_ENTER        EQU 1Ch
SC_P            EQU 19h
SC_LSHIFT       EQU 2Ah
SC_SPACE        EQU 39h
SC_UP           EQU 48h
SC_DOWN         EQU 50h
SC_LEFT         EQU 4Bh
SC_RIGHT        EQU 4Dh
 
; ---- physics (8.8 fixed point) ----
WALK_ACCEL      EQU 0020h
FRICTION        EQU 0010h
MAX_WALK        EQU 0180h
MAX_RUN         EQU 0280h
GRAVITY         EQU 0040h
JUMP_START      EQU 0FA80h
JUMP_CUTOFF     EQU 0FE00h
MAX_FALL        EQU 0400h
STOMP_BOUNCE    EQU 0FD00h
GOOMBA_SPEED    EQU 0080h
KOOPA_SPEED     EQU 00C0h
SHELL_SPEED     EQU 0300h
MUSHROOM_SPEED  EQU 0100h
 
; ---- game limits ----
START_LIVES     EQU 3
MAX_LIVES       EQU 99
LEVEL_TIME      EQU 300
COINS_FOR_LIFE  EQU 100
MAX_HP          EQU 2
MAX_ENEMIES     EQU 8
MAX_SCORE_HI    EQU 000Fh
MAX_SCORE_LO    EQU 423Fh
 
; ---- points ----
PTS_COIN        EQU 200
PTS_KICK        EQU 400
PTS_SHELL_KILL  EQU 500
PTS_MUSHROOM    EQU 1000
PTS_BRICK       EQU 50
PTS_PER_SECOND  EQU 50
STOMP_MAX       EQU 10
 
; ---- timings ----
FRAME_RATE      EQU 30
TICKS_PER_SEC   EQU FRAME_RATE
PIT_DIVISOR     EQU 1193182 / FRAME_RATE   ; timer 0 divisor for FRAME_RATE ticks per second
BIOS_STEP       EQU 3                      ; BIOS clock gets 3 of every 5 ticks
BIOS_DIV        EQU 5                      ;   (about 18.2 / 30)
INVULN_FRAMES   EQU 2*FRAME_RATE
FLAT_FRAMES     EQU FRAME_RATE
KICK_GRACE      EQU 8
DEATH_FRAMES    EQU FRAME_RATE*3/2
LIFELOST_FRAMES EQU 2*FRAME_RATE
SLIDE_FRAMES    EQU FRAME_RATE
WALK_FRAMES     EQU FRAME_RATE
DEATH_HOP       EQU 48
 
; ---- game states ----
STATE_TITLE     EQU 0
STATE_PLAYING   EQU 1
STATE_PAUSED    EQU 2
STATE_DYING     EQU 3
STATE_LIFELOST  EQU 4
STATE_WIN       EQU 5
STATE_LEVELDONE EQU 6
STATE_GAMEOVER  EQU 7
STATE_EXIT      EQU 8
 
; ---- enemy types ----
ENEMY_NONE      EQU 0
ENEMY_GOOMBA    EQU 1
ENEMY_KOOPA     EQU 2
ENEMY_SHELL     EQU 3
ENEMY_MUSHROOM  EQU 4          ; power-up item stored in the enemy table
 
; ---- enemy states ----
ENS_WAIT        EQU 0
ENS_WALK        EQU 1
ENS_FLAT        EQU 2
ENS_SHELL_STILL EQU 3
ENS_SHELL_SLIDE EQU 4
 
; ---- enemy record layout ----
EN_TYPE         EQU 0
EN_STATE        EQU 1
EN_X            EQU 2
EN_Y            EQU 4
EN_SPEED        EQU 6
EN_DIR          EQU 8
EN_TIMER        EQU 9
EN_VY           EQU 10
EN_SIZE         EQU 12
