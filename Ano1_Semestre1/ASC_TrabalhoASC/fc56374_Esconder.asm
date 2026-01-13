;Vasco Miguel Raimão Maria fc56374

section .data
MensagemDeErro: db 'Numer of arguments invalid. Please enter valid number', 10 
MensagemDeErroLength: equ $-MensagemDeErro
character: db 0

section .bss
imagem: resw 6000
ficheiroTxt: resb 900

section .text
global _start
default rel
_start:
 
    pop rdi
    cmp rdi, 4
    jne erro
    

lerTxt:
    mov rax, 2
    pop rdi
    pop rdi
    mov rsi, 0
    syscall
    
    mov rdi, rax 
    mov rax, 0
    mov rsi, ficheiroTxt
    mov rdx, 900
    syscall
                        
lerImagem:
    mov rax, 2
    pop rdi
    mov rsi,0
    syscall
    
    mov rdi, rax
    mov rax, 0
    mov rsi, imagem
    mov rdx, 6000
    syscall
    mov esp, dword[imagem+10]
    xor r9, r9
    xor r12, r12
    
criarImagem:
    pop rdi
    mov rax, 85
    mov rsi, 00200q | 00400q
    syscall
    mov rdi, rax
    
    mov rax, 1
    mov rsi, imagem
    mov rdx, 60000000  
    
charEscondido1:
    ; bit 1
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 7   
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    
    ;bit 2
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 6
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
            
    ;bit 3 pula o alfa
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 5
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    add esp, 2
    
    ;bit 4
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 4
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    
    ;bit 5
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 3
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    
    ;bit 6 pula o alfa
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 2
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    add esp, 2
    
    ;bit 7
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 1
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    
    ;bit 8
    mov r10b, byte [ficheiroTxt+r12]    
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    cmp byte [ficheiroTxt+r12],0
    je editado
    inc r12
    
    
charEscondido2:
    ;bit 1 pula o alfa
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 7
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    add esp, 2
    
    ;bit 2
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 6
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    
    ;bit 3
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 5
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    
    ;bit 4 pula o alfa
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 4
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    add esp, 2
    
    ;bit 5
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 3
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    
    ;bit 6
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 2
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    
    ;bit 7 pula o alfa 
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 1
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    add esp, 2
    
    ;bit 8
    mov r10b, byte [ficheiroTxt+r12]
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    cmp byte [ficheiroTxt+r12],0
    je editado
    inc r12
       
    
charEscondido3:
    ;bit 1              
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 7
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    
    ;bit 2 pula o alfa
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 6
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    add esp, 2
    
    ;bit 3
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 5
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    
    ;bit 4
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 4
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    
    ;bit 5 pula o alfa
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 3
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    add esp, 2
    
    ;bit 6
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 2
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    
    ;bit 7
    mov r10b, byte [ficheiroTxt+r12]
    shr r10b, 1
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    
    ;bit 8 pula o alfa
    mov r10b, byte [ficheiroTxt+r12]
    and r10b, 00000001b
    and byte [imagem+esp], 11111110b
    or byte [imagem+esp], r10b
    inc esp
    cmp byte [ficheiroTxt+r12],0
    je editado
    inc r12
    jmp charEscondido1
    
editado:
    mov rax, 1
    mov rsi, imagem
    mov rdx, 60000
    syscall
    jmp final    
erro:
;imprime o erro
    mov rax, 1
    mov rsi, MensagemDeErro
    mov rdx, MensagemDeErroLength
    syscall
    
final:
;termina o programa
    mov rax, 60
    xor rdi, rdi
    syscall
    