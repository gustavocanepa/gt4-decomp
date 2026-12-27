/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 23 of 166 instructions differ by position, 9 when the rows are aligned.
   Not part of the build.
   Has the IPU decode the blocks of one macroblock into request->blocks (DMA channel 3, then the
   BDEC command). Returns 2 if the macroblock has no coded blocks, 1 at a start code, 3 on a decoding
   error and 0 otherwise. The field names follow the bits they set in IPU_CTRL and BDEC.

   Missing: the wait before the last status read, the same bc0f loop as in func_00562820 (five nop,
   bc0f back to the first, two nop). With one nop in its place, all other instructions agree. */
typedef unsigned int u32;

struct BlockRequest {
    unsigned char *blocks;               /* 0x00 */
    int macroblock_type;                 /* 0x04 */
    int picture_coding_type;             /* 0x08 */
    int dct_type;                        /* 0x0C */
    int quantizer_scale;                 /* 0x10 */
    int alternate_scan;                  /* 0x14 */
    int intra_dc_precision;              /* 0x18 */
    int intra_vlc_format;                /* 0x1C */
    int q_scale_type;                    /* 0x20 */
    int reset_dc_predictors;             /* 0x24 */
};

extern "C" void func_0054D5C8(void);
extern "C" int func_0054D888(void);
extern "C" int func_005B72A8(void);
extern "C" int func_005B72F8(void);

#define REG(x) (*(volatile u32 *)(x))
#define IPU_CTRL (*(volatile int *)0x10002010)
#define SYNC() __asm__ volatile("sync")

extern "C" int func_00568248(BlockRequest *request)
{
    int intra = request->macroblock_type & 1;
    u32 value;
    int timeout;

    if (!intra && !(request->macroblock_type & 2))
        return 2;

    value = (request->picture_coding_type << 24) & 0x07000000;
    if (request->alternate_scan)
        value |= 0x00100000;
    value |= (request->intra_dc_precision << 16) & 0x00030000;
    if (request->intra_vlc_format)
        value |= 0x00200000;
    if (request->q_scale_type)
        value |= 0x00400000;
    func_0054D5C8();
    REG(0x10002010) = value;
    SYNC();

    value = 0x20000000;
    if (intra)
        value = 0x28000000;
    if (request->reset_dc_predictors)
        value |= 0x04000000;
    value |= (request->quantizer_scale << 16) & 0x001F0000;
    if (request->dct_type)
        value |= 0x02000000;

    REG(0x1000B010) = ((u32)request->blocks & 0x0FFFFFFF) | 0x80000000;
    SYNC();
    REG(0x1000B020) = 0x30;
    SYNC();
    while (IPU_CTRL < 0)
        ;

    {
        volatile u32 *chcr = (volatile u32 *)0x1000B000;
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

    REG(0x10002000) = value;
    SYNC();
    timeout = 4000000;
    while (IPU_CTRL < 0 && --timeout > 0) {
        value = REG(0x10002020);
        if (((value >> 8) & 0xF) == 0)
            func_0054D888();
    }
    if (timeout == 0)
        value = IPU_CTRL;

    value = IPU_CTRL;
    if (value & 0x8000)
        return 1;
    if (value & 0x4000)
        return 3;
    return 0;
}
