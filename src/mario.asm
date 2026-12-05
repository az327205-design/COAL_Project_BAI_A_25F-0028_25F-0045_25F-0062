[org 0x0100]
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
%include "enemies.inc"       
%include "items.inc"         
%include "ui.inc"            
%include "states.inc"         
%include "sound.inc"         
%include "polish.inc"        
%include "gameflow.inc"       
 
start:
    jmp GameMain                ; GameMain is in gameflow.inc
