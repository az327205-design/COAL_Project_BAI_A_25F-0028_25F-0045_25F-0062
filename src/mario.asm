ORG 100h
jmp start                     
 
%include "constants.inc"      
%include "variables.inc"      
%include "video.inc"          
%include "framebuf.inc"      
%include "level.inc"         
%include "sprites.inc"       
%include "camera.inc"       
%include "keyboard.inc"     
%include "timer.inc"          
%include "physics.inc"       
%include "collide.inc"       
%include "sound.inc"  
%include "enemies.inc"        
 
start:
    mov ax, 4C00h              
    int 21h
