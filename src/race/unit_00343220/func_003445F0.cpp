#include "race/race_display_update.h"

struct VEntry {
    s16 delta;
    s16 index;
    s32 (*fn)(void *, void *);
};

struct Owner {
    char pad0[0x10140];
    VEntry *vtbl;
};

extern "C" s32 func_003445F0(Automobile *self) {
    Owner *o = (Owner *)self->conductor;
    VEntry *e = o->vtbl + 34;
    return e->fn((char *)o + e->delta, self);
}
