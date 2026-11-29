ORG 100h
jmp start
 
%include "constants.inc"
%include "variables.inc" 
%include "sound.inc"          

 
start:
    mov ax, 4C00h              
    int 21h
