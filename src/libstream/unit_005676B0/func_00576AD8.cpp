/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" void func_005AE598(void *start, void *end);
extern "C" void func_005AE618(void *start, void *end);

/* Writes back the data cache over [p, p + size), with the interrupt-safe variant when interrupts are off. */
extern "C" void func_00576AD8(void *buf, int size) {
    char *p = (char *)buf;
    unsigned int status;
    void (*sync)(void *, void *);

    __asm__ volatile("sync.p");
    __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    sync = func_005AE598;
    if (!(status & 1))
        sync = func_005AE618;
    sync(p, p + size - 1);
}
