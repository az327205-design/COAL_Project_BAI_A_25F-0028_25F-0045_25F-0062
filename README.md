# COAL_Project_BAI_A_25F-0028_25F-0045_25F-0062
Super Mario Engine: a 16-bit platform game in x86 Assembly (NASM + DOSBox) for EL2003 COAL
## Deviations and design notes
 
### 1. Vertical position is unsigned
mario_y (the feet position) is an unsigned 8.8 value, so it wraps at 256
pixels. Pit checks (y >= 192) and falling must compare it as unsigned
(JA/JB, not JG/JL). The death fall must stop before y reaches 256.
 
### 2. Frame rate
The physics values in Appendix A.5 assume about 30 frames per second.
FRAME_RATE is 30 only if Module 8 speeds up the timer. If we keep the
default timer, we set FRAME_RATE to 18 and scale the physics values so
the movement feels the same. All frame counts follow from FRAME_RATE.
 
## Project layout
 
mario.asm is the only .asm file. It lists the .inc files with %include and
starts the game. Each .inc file holds one part of the code (build.bat is unchanged).
 
| File | What is inside |
|------|----------------|
| constants.inc | all EQU values (screen, tiles, colours, keys, physics, states, enemy layout) |
| variables.inc | Mario, camera, score, clock, keys, enemies and score tables |
| video.inc | Modules 1-2: video mode, PutPixel, FillRect, WaitVRetrace |
| framebuf.inc | copies the off-screen buffer to the screen |
| level.inc | Modules 3 and 5: map data, tile drawing, RenderLevel, MapIndex |
| sprites.inc | Module 4: sprites, drawing and erasing Mario and enemies |
| camera.inc | Module 6: scrolling camera |
| keyboard.inc | Module 7: keyboard handler |
| timer.inc | Module 8: timer handler and frame pacing |
| physics.inc | Module 9: Mario movement and tile collisions |
| collide.inc | Module 10: enemy collisions and flagpole |
| enemies.inc | Module 11: enemies |
| items.inc | Module 12: blocks, coins, scoring |
| ui.inc | Module 13: font and HUD |
| states.inc | Modules 14-15: title, win, game over, level reset |
| sound.inc | PC speaker sound effects |
| polish.inc | pause and time bonus |
| gameflow.inc | start-up, main loop and exit |