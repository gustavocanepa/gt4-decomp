/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "spr.h"
// Resets one DMA channel's registers, clears the two state bytes of its scratchpad slot and
// creates the channel's semaphore.
struct Dma { int x0; char p4[0xc]; int x10; char p14[0x1c]; int x30; char p34[0xc]; int x40; char p44[0xc]; int x50; char p54[0x2c]; int x80; };
extern volatile Dma *D_00629DC8[];
struct Flags { char pad[0xc]; volatile unsigned char f0; volatile unsigned char f1; };
struct SemaParam { int attr; int count; int max_count; char pad[0x14]; };
struct Slot { char pad[0x64]; int sema; };
extern "C" int func_005ADCA0(SemaParam *);
static inline Flags *get_flags(void *area, int offset) { return (Flags *)((char *)area + offset); }
static inline Slot *get_slot(void *base, int offset) { return (Slot *)((char *)base + offset); }
extern "C" void func_004A0D00(int ch, int value) {
    char *s = (char *)spr_base();
    volatile Dma *d = D_00629DC8[ch];
    int offset = ch * 12 + 0x10;
    Flags *fl = get_flags(s + 0x50, offset);
    SemaParam param;
    d->x0 = value;
    d->x10 = 0;
    d->x30 = 0;
    d->x40 = 0;
    d->x50 = 0;
    d->x80 = 0;
    fl->f1 = 0;
    fl->f0 = 0;
    param.max_count = 1;
    param.count = 1;
    get_slot(s, offset)->sema = func_005ADCA0(&param);
}
