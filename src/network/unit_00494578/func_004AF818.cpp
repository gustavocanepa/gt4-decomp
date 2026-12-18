#include "types.h"

struct VEntry { s16 delta; s16 index; s32 (*fn)(void *, void *); };
struct VObj { char pad[0xA4]; VEntry *vtbl; };
extern "C" VObj *network__readWordAt0x38Via0x4(void *);

extern "C" s32 func_004AF818(void *self) {
    VObj *o = network__readWordAt0x38Via0x4(self);
    VEntry *e = &o->vtbl[17];
    return e->fn((char *)o + e->delta, self);
}
