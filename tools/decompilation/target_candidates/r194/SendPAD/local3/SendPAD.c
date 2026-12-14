extern void (*pad_send_callback)(void);
void SendPAD(void) { int local; register void (*fn)(void) __asm__("$9")=pad_send_callback; __asm__ volatile("" : "=r"(fn) : "0"(fn) , "m"(local)); fn(); __asm__ volatile("" : : "m"(local)); }
