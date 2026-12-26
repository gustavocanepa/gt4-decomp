/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Services the stream event queue. Clears both slot owners to -1 and walks
   the queue once. In mode 0 every queued event owns the slot equal to its id.
   In mode 1 the event's channel comes from bits 56-57 of its 64-bit time key
   (2 selects channel 0, 1 selects channel 1); func_005654D8 maps the channel
   to a slot index and the event's id becomes that slot's owner. Other modes
   leave the slots free. Finally both slots are flagged as changed. */
#include "types.h"

struct Event {
    s32 id;
    s32 pad;
    u64 time;
};

struct Node;

struct Link {
    Node *next;
    Node **prev;
};

struct Node {
    s32 used;
    s32 pad;
    Event ev;
    Link link;
};

struct Queue {
    Node *first;
    Node **last;
};

/* The slot index for a channel: returns its second argument and reads no memory, so it is declared const.
   pure gives the same code, so the original spelling is not known. */
extern "C" s32 func_005654D8(s32 *slots, s32 ch) __attribute__((const));

struct Obj {
    Queue queue;
    Node nodes[2];
    s32 mode;
    s32 slot[2];
    s32 flag[2];
    s32 sema;
};

extern "C" void func_005654E0(Obj *self)
{
    s32 i;
    Node *n;

    for (i = 0; i < 2; i++)
        self->slot[i] = -1;

    for (n = self->queue.first; n != 0; n = n->link.next)
        ;

    switch (self->mode) {
    case 0:
        for (n = self->queue.first; n != 0; n = n->link.next)
            self->slot[n->ev.id] = n->ev.id;
        break;
    case 1:
        for (n = self->queue.first; n != 0; n = n->link.next) {
            u64 kind = n->ev.time & 0x0300000000000000ULL;
            if (kind == 0x0200000000000000ULL)
                self->slot[func_005654D8(self->slot, 0)] = n->ev.id;
            if (kind == 0x0100000000000000ULL)
                self->slot[func_005654D8(self->slot, 1)] = n->ev.id;
        }
        break;
    }

    for (i = 0; i < 2; i++)
        self->flag[i] = 1;
}
