#include "types.h"

struct VEntry {
    s16 delta;
    s16 index;
    s32 (*fn)(void *);
};

struct VObj {
    char pad0[4];
    char *vtbl;
};

extern "C" void *func_002405A8(s32 *arg0, void *arg1);
extern "C" void mStorageHandle__copyRetained(void *arg0, s32 *arg1);
extern "C" void mStorageHandle__destroy(void *arg0, int arg1);
extern "C" void mStorageHandle__initRetained(void *arg0, s32 *arg1);

extern "C" void *func_002406E0(void *arg0) {
    s32 sp[8];
    s32 i = 0;
    do {
        func_002405A8(sp, (void *)i);
        i++;
        VObj *o = (VObj *)sp[0];
        VEntry *e = (VEntry *)(o->vtbl + 0x198);
        s32 r = e->fn((char *)o + e->delta);
        if (r != 0) {
            mStorageHandle__copyRetained(arg0, sp);
            mStorageHandle__destroy(sp, 2);
            return arg0;
        }
        mStorageHandle__destroy(sp, 2);
    } while (i < 3);
    sp[4] = 0;
    mStorageHandle__initRetained(arg0, &sp[4]);
    return arg0;
}
