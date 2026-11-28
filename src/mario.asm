ORG 100h
jmp start
 
%include "constants.inc"
 
start:
    mov ax, 4C00h              
    int 21h
