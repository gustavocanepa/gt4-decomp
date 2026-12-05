/* NOT MATCHING: 13 of 25 instructions differ. Not part of the build. */
typedef volatile unsigned int vu32;
extern "C" void func_0049FF38(void) {
    unsigned int status;
    unsigned int one = 1;
    *(vu32 *)0x10003810 = one;
    *(vu32 *)0x10003C10 = one;
    __asm__ volatile("cfc2.ni %0, $vi28" : "=r"(status));
    status |= 0x202;
    __asm__ volatile("ctc2.ni %0, $vi28" : : "r"(status));
    *(vu32 *)0x10003000 = one;
    *(vu32 *)0x10003010 = 4;
    *(vu32 *)0x10003820 = 6;
    *(vu32 *)0x10003C20 = 6;
}
