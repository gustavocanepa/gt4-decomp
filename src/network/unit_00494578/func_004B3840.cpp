#include "disc_file_state.h"

extern "C" void func_004B3BD0(void *sub, int v);

extern "C" void func_004B3840(DiscLoadObject *o, char *a, unsigned b) {
    o->memory = a;
    o->size = b;
    DiscLoadVEntry *e = &o->vtbl[2];
    int v = e->fn((char *)o + e->delta);
    func_004B3BD0(&o->pool, v);
}
