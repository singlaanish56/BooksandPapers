global ConditionalASM

section .text

ConditionalASM:
    xor rax, rax
.loop:
    mov r10, [rsi + rax]
    add rax, 1
    test r10, 1
    jnz .skip
    nop
.skip:
    cmp rax, rdi
    jb .loop
    ret
