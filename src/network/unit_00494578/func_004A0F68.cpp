/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Waits for the DMA transfer on channel ch to finish. If the channel's busy flag is set, the
 * calling thread queues itself on the channel's waiter list (under the lock taken by
 * func_005B72A8/func_005B72F8) and polls, yielding through func_005ADBC0, until the
 * completion handler clears the flag. After 120 polls it gives up: it clears the flag and the
 * waiter list, clears bit 8 of the channel's DMA control register until it reads back clear,
 * and returns -1. Either way it unlinks its wait node and returns 0 on normal completion. */
#include "spr.h"
#include "dma_channel.h"
namespace {
struct Node { Node *next; int id; };
struct Chan { char state; volatile unsigned char busy; char pad[2]; Node *waiters; int sema; };
typedef __SIZE_TYPE__ ScratchAddress;
struct Sub {
    char pad[0x1C];
    Chan chan[3];
    volatile unsigned char *busy(int ch) {
        // The busy byte is polled in the DMA scratchpad's byte-addressed
        // memory area: slot stride 12, flag at Sub + 0x1D.
        // Compute the byte address in the target pointer-sized unsigned type.
        ScratchAddress base = (ScratchAddress)this;
        return (volatile unsigned char *)(ch * sizeof(Chan) + base + sizeof(pad) + sizeof(chan[0].state));
    }
};
struct Spr { char pad[0x50]; Sub sub; };
}
extern "C" int func_005ADB90();
extern "C" int func_005ADBC0();
extern "C" void func_005ADBF0(int);
extern "C" int func_005B72A8();
extern "C" int func_005B72F8();
extern "C" int func_004A0F68(int ch) throw() {
    Spr *s = (Spr *)spr_base();
    Sub *p = &s->sub;
    Node local;
    int result = 0;
    int count = 0x78;
    if (!*p->busy(ch)) return 0;
    int id = func_005ADB90();
    local.id = id;
    func_005B72A8();
    local.next = p->chan[ch].waiters;
    p->chan[ch].waiters = &local;
    func_005B72F8();
    while (*p->busy(ch)) {
        if (--count < 0) {
            volatile GraphicsDmaChannel *d = D_00629DC8[ch];
            s->sub.chan[ch].busy = 0;
            s->sub.chan[ch].waiters = 0;
            while (d->control & 0x100) d->control &= ~0x100;
            result = -1;
            break;
        }
        func_005ADBC0();
    }
    func_005B72A8();
    Node *prev = 0;
    Node *cur = p->chan[ch].waiters;
    while (cur) {
        if (cur == &local) {
            if (prev) prev->next = local.next;
            else p->chan[ch].waiters = local.next;
            break;
        }
        prev = cur; cur = prev->next;
    }
    func_005B72F8();
    func_005ADBF0(id);
    return result;
}
