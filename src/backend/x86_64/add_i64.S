.text
.globl proisc_x86_64_add_i64
.type proisc_x86_64_add_i64, @function
proisc_x86_64_add_i64:
    leaq (%rdi,%rsi), %rax
    ret
.size proisc_x86_64_add_i64, .-proisc_x86_64_add_i64
.section .note.GNU-stack,"",@progbits
