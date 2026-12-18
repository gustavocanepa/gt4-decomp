/* compiler: ee-gcc2.96-no-strict-aliasing */
/**
 * Implementation and interface bindings for mStorage.
 * Handles component initialization, virtual method dispatch, and subsystem updates.
 */
#include "types.h"

struct RefCounter;

struct Obj {
    char pad0[4];
    char *vt;
};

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

struct VEntry {
    s16 delta;
    s16 index;
    s32 (*fn)(void *, const char *, const char *, s32);
};

extern char D_00698F10[];

extern "C" void mStorageHandle__destroy(void *arg0, int arg1);
extern "C" void mStorage__initHandleFromCast(void *arg0, void *arg1);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" u8 *adhoc__add0x10ToInput_00314920(u8 *arg0);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

static inline const char *c_str(Str *s) {
    s32 len = ((Rep *)s->p)[-1].len;
    if (len == 0) {
        return D_00698F10;
    }
    s->p[len] = 0;
    return s->p;
}

extern "C" void MStorage__write(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 *p_s6;
    s32 *p_s5;
    s32 *p_s1;
    s32 newVal;
    s32 oldVal;

    if (arg2 >= 0x2) {
        mStorage__initHandleFromCast(buf0, arg1);
        p_s6 = buf1;
        hString__initHandleFromCast(p_s6, arg3);
        p_s5 = buf2;
        hString__initHandleFromCast(p_s5, (char *)arg3 + 0x4);
        {
            char *obj;
            VEntry *e;
            char *self;
            Str *k;
            Str *r;
            s32 len;
            s32 t1;

            k = (Str *)adhoc__add0x10ToInput_00314920((u8 *)p_s5[0]);
            len = ((Rep *)k->p)[-1].len;
            obj = (char *)buf0[0];
            e = (VEntry *)(((Obj *)obj)->vt + 0x1C8);
            self = obj + e->delta;
            r = (Str *)adhoc__add0x10ToInput_00314920((u8 *)p_s6[0]);
            t1 = e->fn(self, c_str(r), c_str(k), len);
            if (t1 >= 0) {
                p_s1 = buf3;
                adhoc__boxInt(p_s1, (void *)1);
                if (arg0 != p_s1) {
                    newVal = *p_s1;
                    if (newVal != 0) {
                        RefCounter__retain((RefCounter *)newVal);
                    }
                    oldVal = *arg0;
                    if (oldVal != 0) {
                        RefCounter__release((RefCounter *)oldVal);
                    }
                    *arg0 = newVal;
                }
                HInt__dtor(p_s1, 0x2);
            } else {
                p_s1 = buf3;
                adhoc__boxInt(p_s1, (void *)0);
                if (arg0 != p_s1) {
                    newVal = *p_s1;
                    if (newVal != 0) {
                        RefCounter__retain((RefCounter *)newVal);
                    }
                    oldVal = *arg0;
                    if (oldVal != 0) {
                        RefCounter__release((RefCounter *)oldVal);
                    }
                    *arg0 = newVal;
                }
                HInt__dtor(p_s1, 0x2);
            }
        }
        hStringHandle__destroy(p_s5, 0x2);
        hStringHandle__destroy(p_s6, 0x2);
        mStorageHandle__destroy(buf0, 0x2);
    }
}
