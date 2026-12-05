/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 2 of 85 instructions differ. Not part of the build. */
typedef int ti __attribute__((mode(TI)));
extern "C" void func_0054D3A8(void);
extern "C" void func_0054D470(void);
extern "C" void func_0054D530(int, int);
extern ti D_0064C460[];
#define CTRL (*(volatile int *)0x10002010)
#define CMD (*(volatile unsigned int *)0x10002000)
#define FIFO (*(volatile ti *)0x10007010)
#define SYNC __asm__ volatile("sync" ::: "memory")
extern "C" void func_0054D0F0(void) {
    CTRL = 0x40000000; SYNC; while (CTRL < 0) {}
    CMD = 0; SYNC; while (CTRL < 0) {}
    func_0054D3A8();
    func_0054D470();
    FIFO = D_0064C460[0]; SYNC;
    FIFO = D_0064C460[1]; SYNC;
    CMD = 0x60000000; SYNC; while (CTRL < 0) {}
    func_0054D530(0, 0);
    CTRL = 0x40000000; SYNC; while (CTRL < 0) {}
    CMD = 0; SYNC; while (CTRL < 0) {}
}
