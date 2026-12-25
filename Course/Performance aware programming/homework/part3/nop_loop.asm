global MOVAllBytesASM
global NOPAllBytesASM
global CMPAllBytesASM
global DECAllBytesASM

section .text


MOVAllBytesASM:
    xor rax, rax
.loop:
    mov [rsi+rax], al
    add rax, 1
    cmp rax, rdi
    jb .loop
    ret

NOPAllBytesASM:
    xor rax, rax
.loop:
    db 0x0f, 0x1f, 0x00 ; 3 byte encoding for the nop
    add rax, 1
    cmp rax, rdi
    jb .loop
    ret

CMPAllBytesASM:
    xor rax, rax
.loop:
    add rax, 1
    cmp rax, rdi
    jb .loop
    ret

DECAllBytesASM:
    xor rax, rax
.loop:
    sub rdi, 1
    jnz .loop
    ret


