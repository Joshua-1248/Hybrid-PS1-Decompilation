.set noreorder
.set noat

.section .text.libapi_gpu_cw,"ax",@progbits
.balign 4

.globl GPU_cw
GPU_cw:
    .word 0x240a00a0  # 800728a4
    .word 0x01400008  # 800728a8
    .word 0x24090049  # 800728ac
    .word 0x00000000  # 800728b0
