global NOP1AllBytesASM
global NOP3AllBytesASM
global NOP9AllBytesASM
global NOP6AllBytesASM


section .text


NOP1AllBytesASM:
    xor rax, rax
.loop:
    db 0x0f, 0x1f, 0x00
    add rax, 1
    cmp rax, rdi
    jb .loop
    ret

NOP3AllBytesASM:
    xor rax, rax
.loop:
    nop
    nop
    nop
    add rax, 1
    cmp rax, rdi
    jb .loop
    ret

NOP9AllBytesASM:
    xor rax, rax
.loop:
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    add rax, 1
    cmp rax, rdi
    jb .loop
    ret

NOP6AllBytesASM:
    xor rax, rax
.loop:
    nop
    nop
    nop
    nop
    nop
    nop
    add rax, 1
    cmp rax, rdi
    jb .loop
    ret


