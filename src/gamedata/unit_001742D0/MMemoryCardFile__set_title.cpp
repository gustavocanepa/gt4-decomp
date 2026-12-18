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

struct Holder_174650 {
    char pad0[0x10];
    char *obj;
};

struct VObj_174650 {
    char pad0[0x4C];
    char *vtbl;
};

struct VEntry_174650 {
    s16 delta;
    s16 index;
    s32 (*fn)(void *, const char *);
};

extern char D_00690D10[];

extern "C" void mMemoryCardFile__initHandleFromCast(void *arg0, void *arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" u8 *adhoc__add0x10ToInput_00314920(u8 *arg0);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" void hStringHandle__destroy(void *arg0, s32 arg1);
extern "C" void mMemoryCardFileHandle__destroy(void *arg0, s32 arg1);

static inline const char *c_str(Str *s) {
    s32 len = ((Rep *)s->p)[-1].len;
    if (len == 0) {
        return D_00690D10;
    }
    s->p[len] = 0;
    return s->p;
}

extern "C" void MMemoryCardFile__set_title(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s3;
    s32 *p_s1;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        mMemoryCardFile__initHandleFromCast(buf0, arg1);
        p_s3 = buf1;
        hString__initHandleFromCast(p_s3, arg3);
        {
            u8 *key = (u8 *)p_s3[0];
            VEntry_174650 *e;
            char *obj;
            char *self;
            Str *r;
            s32 t1;
            obj = ((Holder_174650 *)buf0[0])->obj;
            e = (VEntry_174650 *)(((VObj_174650 *)obj)->vtbl + 0x68);
            self = obj + e->delta;
            r = (Str *)adhoc__add0x10ToInput_00314920(key);
            t1 = e->fn(self, c_str(r));
            p_s1 = buf2;
            adhoc__boxInt(p_s1, t1 != 0);
        }
        if (arg0 != p_s1) {
            newVal = *p_s1;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(p_s1, 0x2);
        hStringHandle__destroy(p_s3, 0x2);
        mMemoryCardFileHandle__destroy(buf0, 0x2);
    }
}
