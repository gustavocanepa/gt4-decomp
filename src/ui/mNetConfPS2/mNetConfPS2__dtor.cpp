#include "gt4/mNetConfPS2.h"
typedef int s32;

extern void *mNetConfPS2__vtable;
extern "C" void mNetConf__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

struct VEntry_vcall_0 { short delta; short index; void (*fn)(void *, s32); };
struct Table {
    char pad[0x38];
    VEntry_vcall_0 *vtbl;
};

static inline void vcall_0(Table *o, s32 a0) {
    VEntry_vcall_0 *e = &o->vtbl[1];
    e->fn((char *)o + e->delta, a0);
}

struct mNetConfPS2Layout {
    void *vptr0;
    void *unk4;
    char pad8[0x260];
    Table *table;
};

extern "C" void mNetConfPS2__dtor(mNetConfPS2Layout *self, s32 deleteFlags) {
    self->unk4 = &mNetConfPS2__vtable;
    if (self->table != 0) {
        vcall_0(self->table, 0x3);
    }
    mNetConf__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x470, 0x4, "RefCounter");
    }
}
