#include "types.h"

struct DoubleBuf {
    s32 buf[2];
    s32 arg;
    s32 cur;
};

extern DoubleBuf D_006184C0;
extern "C" void pglDMABuffer(s32, s32);
extern "C" void pglNewFrame(void);

extern "C" void func_001077F8(void) {
    D_006184C0.cur = 1 - D_006184C0.cur;
    pglDMABuffer(D_006184C0.buf[D_006184C0.cur], D_006184C0.arg);
    pglNewFrame();
}
