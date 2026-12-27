.section .rodata
msg:
    .ascii "hi! (assembly version)\n"
    msg_len = . - msg
.text
.globl sayhi_asm
.type sayhi_asm, @function
sayhi_asm:
    movq $1, %rax           /* syscall 1: sys_write */
    movq $1, %rdi           /* fd 1: stdout */
    leaq msg(%rip), %rsi    
    movq $msg_len, %rdx     /* byte length */
    syscall
    xorl %eax, %eax         /* return 0 */
    ret
.size sayhi_asm, .-sayhi_asm
.section .note.GNU-stack,"",@progbits 
