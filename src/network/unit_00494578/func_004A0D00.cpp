/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "spr.h"
// Resets one DMA channel's registers, clears the two state bytes of its scratchpad slot and
// creates the channel's semaphore.
#include "dma_channel.h"
struct Flags { char pad[0xc]; volatile unsigned char f0; volatile unsigned char f1; };
struct SemaParam { int attr; int count; int max_count; char pad[0x14]; };
struct Slot { char pad[0x64]; int sema; };
extern "C" int func_005ADCA0(SemaParam *);
static inline Flags *get_flags(void *area, int offset) { return (Flags *)((char *)area + offset); }
static inline Slot *get_slot(void *base, int offset) { return (Slot *)((char *)base + offset); }
extern "C" void func_004A0D00(int ch, int value) {
    char *s = (char *)spr_base();
    volatile GraphicsDmaChannel *d = D_00629DC8[ch];
    int offset = ch * 12 + 0x10;
    Flags *fl = get_flags(s + 0x50, offset);
    SemaParam param;
    d->control = value;
    d->address = 0;
    d->tagAddress = 0;
    d->addressStack0 = 0;
    d->addressStack1 = 0;
    d->scratchpadAddress = 0;
    fl->f1 = 0;
    fl->f0 = 0;
    param.max_count = 1;
    param.count = 1;
    get_slot(s, offset)->sema = func_005ADCA0(&param);
}
