#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}

struct func_00140C70_S {
    char pad0[0x490];
    s32 unk490;
};

extern "C" void mCarGarage__initHandleFromCast(void *, void *);
extern "C" void *gamedata__readWordAt0x14_00147D80(s32);
extern "C" void race__writeWordAt0x490(void *, s32);
extern "C" void mCarGarageHandle__destroy(void *, s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void MCarGarage__get_slot(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 t1;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        t1 = vcall_58((char *)(*(s32 *)(char *)arg3));
        mCarGarage__initHandleFromCast(buf0, arg1);
        race__writeWordAt0x490(gamedata__readWordAt0x14_00147D80(buf0[0]), t1);
        mCarGarageHandle__destroy(buf0, 2);
    } else {
        p_s2 = buf1;
        mCarGarage__initHandleFromCast(p_s2, arg1);
        adhoc__boxInt(buf0, ((struct func_00140C70_S *)gamedata__readWordAt0x14_00147D80(*p_s2))->unk490);
        if (arg0 != buf0) {
            newVal = buf0[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(buf0, 0x2);
        mCarGarageHandle__destroy(p_s2, 0x2);
    }
}
