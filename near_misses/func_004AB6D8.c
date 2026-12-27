/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 6 of 150 instructions differ (order of the wake-up list address). Not part of the build. */
/* DMA channel interrupt handler. Channel 1 (VIF1) counts finished chunks and starts the next with
   func_004AB930 or ends the readback with func_004AB9C0; channel 2 (GIF) restarts the transfer or resets
   VIF1. When a channel is finished it clears its busy flag and wakes every waiting thread. Returns 1.
   Names are inferred. */
#include "ee_kernel.h"
#include "spr.h"
struct Node { struct Node *next; int id; };
struct Channel { signed char done, busy; struct Node *head; int sema; };
struct State {
    char pad0[0x15];
    signed char x15, x16, x17, x18;
    struct Channel chan[3];
    int pad40;
    void *request;
};
struct Dma { volatile unsigned int chcr; char pad[0x1c]; volatile unsigned int qwc; };
extern struct Dma *D_00629DC8[];
void func_004AB930(volatile struct State *);
void func_004AB9C0(volatile struct State *);
int func_005AEB68(int);
#define VIF1_FBRST (*(volatile unsigned int *)0x10003c10)
int func_004AB6D8(int ch) {
    volatile struct State *s = (volatile struct State *)((char *)spr_base() + 0x50);
    unsigned int chcr = D_00629DC8[ch]->chcr;
    struct Node *n;
    int v;
    if (((chcr >> 2) & 3) == 1) {
        switch ((chcr >> 28) & 7) {
        case 6:
            if ((chcr >> 4) & 3) goto finish;
            break;
        case 7:
            goto finish;
        }
        if (!(chcr & 0x80000000)) {
            s->chan[ch].done = 1;
            goto finish;
        }
        switch (ch) {
        case 1:
            ++s->x15;
            v = s->x15;
            if (v == 2) func_004AB930(s);
            break;
        case 2:
            if (chcr & 0x40000) {
                ++s->x18;
                if (s->x18 == 0) VIF1_FBRST = 8;
            } else {
                if (!(chcr & 0x10000) || (--s->x17, s->x17 >= 0)) {
                    struct Dma *d = (struct Dma *)0x1000a000;
                    v = d->chcr;
                    d->qwc = 0;
                    d->chcr = v | 0x100;
                    __asm__ volatile("sync");
                }
                if (chcr & 0x20000) {
                    ++s->x16;
                    if (s->x16 == 0) VIF1_FBRST = 8;
                }
            }
            break;
        }
        ExitHandler();
        return 1;
    }
    if (s->x15 == 2) {
        func_004AB930(s);
        ExitHandler();
        return 1;
    }
    if (s->request && s->x15 == 0) {
        func_004AB9C0(s);
        ExitHandler();
        return 1;
    }
finish:
    s->chan[ch].busy = 0;
    for (n = s->chan[ch].head; n; n = n->next) func_005AEB68(n->id);
    ExitHandler();
    return 1;
}
