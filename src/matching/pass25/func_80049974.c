/*
 * JP 0x80049974: compiler-generated empty local frame.
 * At -O0 Clang/MIPS-I emits the retail 32-byte stack frame pair exactly.
 */
void func_80049974(void)
{
    char local_frame[32];
    (void)local_frame;
}
