/* compiler: ee-gcc2.96-no-strict-aliasing */
// Starts an IPU transfer: DMA channel 0x1000B400 (source -> IPU) and 0x1000B000 (IPU -> dest),
// then issues the IPU command 0x70000000 | n. Register writes are followed by `sync`.
typedef unsigned int u32;
extern "C" void func_00562D58(int);
extern "C" void func_005ADF20(int);
extern "C" int func_005B72A8(void);
extern "C" int func_005B72F8(void);
extern "C" void func_0054DA18(void);
extern "C" int func_0054DAB8(void);
#define REG(x) (*(volatile u32 *)(x))
#define SYNC() __asm__ volatile("sync")   // hardware ordering barrier, no C equivalent

// Note: a volatile assignment used as a statement is re-read by this compiler (the original lw), so no explicit read-back.
static inline void start(u32 chcr_addr) {
    u32 saved;
    func_005B72A8();
    saved = REG(0x1000f520);
    REG(0x1000f590) = saved | 0x10000; SYNC();
    REG(chcr_addr) |= 0x100; SYNC();
    REG(0x1000f590) = saved & ~0x10000u; SYNC();
    func_005B72F8();
}

extern "C" int func_00562B20(u32 dst, u32 src, u32 n) {
    u32 qwc;
    u32 cmd = 0x70000000;
    cmd |= n & 0x7FF;
    func_00562D58(0);
    REG(0x1000b400) &= ~0xC; SYNC();
    REG(0x1000b410) = src & 0x0FFFFFFF; SYNC();
    qwc = (n * 0x180) >> 4;
    REG(0x1000b420) = qwc; SYNC();
    while ((int)REG(0x10002010) < 0) {}
    func_005ADF20(0); SYNC();
    start(0x1000b400);
    REG(0x1000b010) = dst & 0x0FFFFFFF; SYNC();
    qwc = (n << 10) >> 4;
    REG(0x1000b020) = qwc; SYNC();
    func_0054DA18();
    start(0x1000b000);
    REG(0x10002000) = cmd; SYNC();
    return func_0054DAB8();   // tail call (j), result passed through
}
