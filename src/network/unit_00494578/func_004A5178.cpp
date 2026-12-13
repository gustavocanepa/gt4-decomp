/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Uploads an image to GS memory: flushes and reserves the scratchpad queue (func_004AAFF0/func_004A1F60/func_004A1FA8),
 * builds the BITBLTBUF descriptor (address/64, width/64, psm) and a 4-word packet header, then sends the data in
 * 0xFFF8-quadword chunks through DMA tags whose addresses are converted to physical/SPR form by phys(), and finishes
 * with func_004ABB88. phys() modifies its parameter in place, which gives the original's tail copy and constant order. */
#include "spr.h"
typedef unsigned int u32;
struct Scratch { char pad[0x1F8]; u32 *cur; char pad1FC[0x220 - 0x1FC]; u32 x220; u32 x224; };
extern "C" void func_004AAFF0(void *);
extern "C" unsigned int *func_004A1F60(void *, unsigned int);
extern "C" unsigned int *func_004A1FA8(void *, unsigned int);
extern "C" int func_004ABB88(u32 *, u32 *, int, int, int, int);
/* Scratchpad (0x7xxxxxxx) source addresses get the SPR bit for the DMA tag. */
static inline u32 phys(u32 a) { u32 m = a & 0x70000000; a &= 0x0FFFFFFF; if (m == 0x70000000) a |= 0x80000000; return a; }
extern "C" void func_004A5178(u32 addr, int psm, int width, int a3, int a4, int a5, int a6, u32 src) {
    Scratch *s = (Scratch *)spr_base();
    u32 desc[4];
    func_004AAFF0(s);
    func_004A1F60(s, 0x40000);
    func_004A1FA8(s, 0x40000);
    desc[0] = ((addr >> 6) & 0xFFFF) | ((((width + 63) >> 6) & 0xFF) << 16) | (psm << 24);
    u32 *p = s->cur;
    p[0] = 0x90000006;
    p[1] = 0;
    p[2] = 0x13000000;
    p[3] = 0x51000006;
    p += 4;
    int n = func_004ABB88(p, desc, a3, a4, a5, a6);
    p += 0x18;
    if (n > 0xFFF8) {
        int lim = 0xFFF8;
        do {
            p[0] = lim;
            p[1] = phys(src);
            n -= lim;
            p[2] = 1;
            p[3] = 0;
            src += 0xFFF80;
            p += 4;
        } while (n > lim);
    }
    p[0] = n;
    p[1] = phys(src);
    p[2] = s->x220;
    p[3] = s->x224;
    p += 4;
    s->cur = p;
}
