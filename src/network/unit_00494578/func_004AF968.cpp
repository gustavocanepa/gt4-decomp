#include "types.h"

struct VEntry {
    s16 delta;
    s16 index;
    s64 (*fn)(void *self, s32 a, s32 b, s32 c);
};

struct Manager {
    char pad0[0xA4];
    VEntry *vtbl;
};

extern "C" Manager *network__readWordAt0x38Via0x4(void);

extern "C" s32 func_004AF968(s32 a, s32 b, s32 c) {
    Manager *m = network__readWordAt0x38Via0x4();
    VEntry *e = &m->vtbl[21];
    return e->fn((char *)m + e->delta, a, b, c);
}
