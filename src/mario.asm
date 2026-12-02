ORG 100h
jmp start
 
%include "constants.inc"
%include "variables.inc" 
%include "sound.inc"    
%include "video.inc"
%include "framebuf.inc"       
%include "sprites.inc"
%include "camera.inc"
%include "level.inc"  
%include "keyboard.inc"
%include "timer.inc"      

 
start:
    mov ax, 4C00h              
    int 21h
