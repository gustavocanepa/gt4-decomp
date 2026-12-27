/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 17 of 148 instructions differ by position, 8 when the rows are aligned.
   Not part of the build.
   Starts a DMA transfer to or from the scratchpad (channel 9 or 8), interleaved when skip is not
   zero, and waits for it to end. Bit 0 of flags leaves out the data cache flush.

   Missing: the wait after func_005B72F8, a loop on the DMAC condition (five nop, bc0f back to the
   first, two nop). No C source emits bc0f. The other 140 instructions agree. */
typedef unsigned int u32;

extern "C" int func_005627D0(u32 stat, u32 mask);
extern "C" int func_005ADF20(int);
extern "C" int func_005B72A8(void);
extern "C" int func_005B72F8(void);

#define REG(x) (*(volatile u32 *)(x))
#define SYNC() __asm__ volatile("sync")

extern "C" int func_00562820(u32 dst, u32 src, u32 size, u32 transfer, u32 skip, u32 flags)
{
    int toScratchpad = (dst & 0x70000000) == 0x70000000;

    if (skip == 0) {
        REG(toScratchpad ? 0x1000D400 : 0x1000D000) = 0;
        SYNC();
    } else {
        u32 value = 8;
        REG(toScratchpad ? 0x1000D400 : 0x1000D000) = value;
        SYNC();
        value = ((transfer >> 4) << 16) & 0xFF0000;
        value |= (skip >> 4) & 0xFF;
        REG(0x1000E030) = value;
        SYNC();
    }

    if (toScratchpad) {
        REG(0x1000D480) = dst & 0x3FFF;
        SYNC();
        REG(0x1000D410) = src & 0x0FFFFFFF;
        SYNC();
        REG(0x1000D420) = size >> 4;
        SYNC();
        func_005627D0(0x200, 0x200);
    } else {
        REG(0x1000D080) = src & 0x3FFF;
        SYNC();
        REG(0x1000D010) = dst & 0x0FFFFFFF;
        SYNC();
        REG(0x1000D020) = size >> 4;
        SYNC();
        func_005627D0(0x100, 0x100);
    }

    if ((flags & 1) == 0) {
        func_005ADF20(0);
        SYNC();
    }

    {
        volatile u32 *chcr = (volatile u32 *)(toScratchpad ? 0x1000D400 : 0x1000D000);
        u32 enable;

        func_005B72A8();
        enable = REG(0x1000F520);
        REG(0x1000F590) = enable | 0x10000;
        REG(0x1000F590);
        SYNC();
        *chcr |= 0x100;
        (void)*chcr;
        SYNC();
        REG(0x1000F590) = enable & ~0x10000;
        REG(0x1000F590);
        SYNC();
        func_005B72F8();
    }

    if (toScratchpad) {
        REG(0x1000E020) &= ~0x200;
        SYNC();
    } else {
        REG(0x1000E020) &= ~0x100;
        SYNC();
    }
    return 0;
}
