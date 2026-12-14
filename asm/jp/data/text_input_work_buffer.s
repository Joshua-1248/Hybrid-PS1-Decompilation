.set noreorder
.set noat

.section .data.text_input_work_buffer,"aw",@progbits
.balign 2
.globl text_input_work_buffer
text_input_work_buffer:
    .space 32, 0
    # 16 x u16 work entries: at most 15 payload values plus terminating zero.
    # func_80044EC8 and func_80044FA8 prove +2 stride, <15 payload cap, and terminator.
