;Vasco Miguel Raimão Maria fc56374
section .bss
ficheiro: resw 6000
section .data
mensagem: db 'Number of arguments invalid. Please enter valid number',10
mensagem_length: equ $-mensagem
char: db 0
section .text
global _start
default rel 
_start:
    pop rdi
    cmp rdi, 2
    jne erro
      
;abrir o ficheiro
abrir_o_ficheiro:
    mov rax, 2 
    pop rdi
    pop rdi
    mov rsi, 0
    syscall
    
    mov rdi, rax
    mov rax, 0
    mov rsi, ficheiro
    mov rdx, 6000
    syscall
    mov esp, dword [ficheiro+10]
    xor rbx, rbx
ciclo1:
    ;bit 1
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    inc esp
    
    ;bit 2
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    inc esp
    
    ;bit 3 pula o alfa
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    add esp, 2
    
    ;bit4
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    inc esp
    
    ;bit5
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    inc esp
    
    ;bit6  pula o alfa
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    add esp, 2
    
    ;bit7
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    inc esp
    
    ;bit 8
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl 
    inc esp
    mov ebp, 1
    jmp ImprimirChar
    
ciclo2:
    ;bit 1     pula o alfa
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    add esp, 2 
    
    ;bit 2
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    inc esp
    
    ;bit3
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    inc esp
    
    ;bit4    pula o alfa
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    add esp, 2 
    
    ;bit5
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    inc esp
    
    ;bit6
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    inc esp
    
    ;bit7    pula o alfa
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    add esp, 2 
    
    ;bit8
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl 
    inc esp
    mov ebp, 2
    jmp ImprimirChar
    
ciclo3:
    ;bit1
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    inc esp
    
    ;bit2   pula o alfa
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    add esp, 2 
    
    ;bit3
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    inc esp
    
    ;bit4
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    inc esp
    
    ;bit5  pula o alfa
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    add esp, 2 
    
    ;bit6
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    inc esp
    
    ;bit7
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl
    shl bh, 1  
    inc esp
    
    ;bit8   pula o alfa
    mov cl, byte [ficheiro+esp]
    and cl, 00000001b
    or bh, cl 
    add esp, 2 
    mov ebp, 3
     
ImprimirChar:

    cmp bh, 0x00
    je final
    mov [char], bh
    mov rax, 1
    mov rdi, 1
    mov rsi, char
    mov rdx, 1
    syscall
    xor rbx, rbx
    cmp ebp, 1
    je ciclo2
    cmp ebp, 2
    je ciclo3
    cmp ebp, 3
    je ciclo1
;imprime o caractere escondido e depois quando encontra oito 0 em uma linha significa que a mensagem acabou    
erro:
   mov rax, 1
   mov rdi, 1
   mov rsi, mensagem
   mov rdx, mensagem_length
   syscall
;imprime o erro   
final:
    mov rax, 60
    xor rdi, rdi
    syscall
    ;termina o programa