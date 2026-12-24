/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 6 of 150 instructions differ. Not part of the build. */
/* D92 policy audit: without volatile on RAM state (the vs8 flags and Request *volatile request); the DMA/VIF registers stay volatile (rejected constructs) the draft is 125 of 150 (the rules count that figure). */
/* D201 ruling: in the clean form the path3 test is written if (!(chcr & 0x40000)) { restart arm } else
 * { path3_wait arm } (an equivalent branch order): 124 of 150 (work/r297/clean_004AB6D8_124.cpp). */
/* D86: the handler exit is written as plain sync/ei statements (it was a do { } while (0)
 * macro): the code is identical. */
/* Left: in the wake-up tail combine merges lists = d + 0x10; h = lists + offset; n = *h into
 * h = d + offset; n = h[0x10 / 4] (lw 0x10(v0) after a copy of the flags pointer); retail keeps
 * addiu v1,a2,0x10; addu v1,v1,v0; lw 0(v1), with the flags pointer in a0. */
#include "spr.h"
// DMA channel interrupt handler: follows the end of a transfer on channel ch, restarts the
// GIF/VIF1 paths that wait for it and wakes the threads queued on the channel.
typedef unsigned int u32;
typedef volatile signed char vs8;
struct Node { Node *next; int id; };
struct Request;
struct Work {
    char pad0[0x15];
    vs8 vif1_state;
    vs8 vif1_wait;
    vs8 gif_hold;
    vs8 path3_wait;
    char pad19[0x44 - 0x19];
    Request *volatile request;
};
struct Flags { char pad[0xC]; vs8 done; vs8 busy; };
struct Dma { volatile u32 chcr; char pad4[0x1C]; volatile u32 qwc; };
extern Dma *D_00629DC8[];
extern "C" void func_004AB930(Work *);
extern "C" void func_004AB9C0(Work *);
extern "C" void func_005AEB68(int);
#define GIF_DMA ((Dma *)0x1000A000)
#define VIF1_FBRST (*(volatile u32 *)0x10003C10)
static inline Flags *get_flags(void *base, int offset) { return (Flags *)((char *)base + offset); }
static inline Node **get_head(void *base, int offset) { return (Node **)((char *)base + offset); }
extern "C" int func_004AB6D8(int ch) {
    Work *d = (Work *)((char *)spr_base() + 0x50);
    u32 chcr = D_00629DC8[ch]->chcr;
    // One scratch value for the VIF1 state check and the GIF CHCR read: used in two blocks it is
    // allocated after the block-local 0x1000A000 pointer, which keeps the pointer in v0.
    int c;
    if (((chcr >> 2) & 3) == 1) {
        switch ((chcr >> 28) & 7) {
        case 6:
            if ((chcr >> 4) & 3) goto finish;
            break;
        case 7:
            goto finish;
        }
        if (!(chcr & 0x80000000)) {
            int offset = ch * 12 + 0x10;
            get_flags(d, offset)->done = 1;
            goto finish;
        }
        switch (ch) {
        case 1:
            d->vif1_state++;
            c = d->vif1_state;
            if (c == 2) func_004AB930(d);
            break;
        case 2:
            if (chcr & 0x40000) {
                d->path3_wait++;
                if (d->path3_wait == 0) VIF1_FBRST = 8;
            } else {
                if (chcr & 0x10000) {
                    d->gif_hold--;
                    if (d->gif_hold < 0) goto no_restart;
                }
                {
                    c = GIF_DMA->chcr;
                    GIF_DMA->qwc = 0;
                    GIF_DMA->chcr = c | 0x100;
                    __asm__ volatile("sync");
                }
            no_restart:
                if (chcr & 0x20000) {
                    d->vif1_wait++;
                    if (d->vif1_wait == 0) VIF1_FBRST = 8;
                }
            }
            break;
        }
        __asm__ volatile("sync");
        __asm__ volatile("ei");
        return 1;
    }
    if (d->vif1_state == 2) {
        func_004AB930(d);
        __asm__ volatile("sync");
        __asm__ volatile("ei");
        return 1;
    }
    if (d->request && d->vif1_state == 0) {
        func_004AB9C0(d);
        __asm__ volatile("sync");
        __asm__ volatile("ei");
        return 1;
    }
finish:
    {
        int offset = ch * 12 + 0x10;
        get_flags(d, offset)->busy = 0;
        for (Node *n = *get_head((char *)d + 0x10, offset); n; n = n->next) func_005AEB68(n->id);
    }
    __asm__ volatile("sync");
    __asm__ volatile("ei");
    return 1;
}
