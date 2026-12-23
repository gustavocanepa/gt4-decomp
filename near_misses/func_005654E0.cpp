/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 5 of 110 instructions differ. Not part of the build.
 * D124: from the tracker form res4/5654e0/slots_after_kind. Oracle: 2 scheduler picks (loop-invariant
 * hoist order: retail hoists the two 64-bit masks before slots = o + 0x4C, this draft slots first).
 * slots declared before kind 5; slots at function scope 9; slots indexed directly 99; the kind as
 * (flags >> 56) & 3 95; named mask locals 9; else-if 99. */
typedef unsigned long long u64;
/* Rebuilds the two channel slots from the event list: mode 0 maps every entry by id, mode 1
   gives channel-1/channel-2 events (bits 56-57 of the flags) a slot from func_005654D8.
   Names are provisional. */
struct Entry { char pad0[8]; int id; char padC[4]; u64 flags; Entry *next; };
struct Obj { Entry *first; char pad4[0x44]; int mode; int slot[2]; int ready[2]; };
extern "C" int func_005654D8(int *slots, u64 channel);

extern "C" void func_005654E0(Obj *o) {
    int i;
    Entry *e;
    for (i = 0; i < 2; i++) o->slot[i] = -1;
    Entry *first = o->first;
    for (e = first; e; e = e->next)
        ;
    switch (o->mode) {
    case 0:
        for (e = first; e; e = e->next)
            o->slot[e->id] = e->id;
        break;
    case 1: {
        for (e = first; e; e = e->next) {
            u64 kind = e->flags & (3ULL << 56);
            int *slots = o->slot;
            if (kind == (2ULL << 56))
                o->slot[func_005654D8(slots, 0)] = e->id;
            if (kind == (1ULL << 56))
                o->slot[func_005654D8(slots, 1)] = e->id;
        }
        break;
    }
    }
    for (i = 0; i < 2; i++) o->ready[i] = 1;
}
