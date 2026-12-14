/* Invoke the function pointer installed by send_pad. */
extern void (*pad_send_callback)(void);
void SendPAD(void) {
    register void (*fn)(void) __asm__("$9") = pad_send_callback;
    __asm__ volatile("" : "=r"(fn) : "0"(fn));
    fn(); __asm__ volatile("" ::: "$31");
}
