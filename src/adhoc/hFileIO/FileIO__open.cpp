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
extern "C" void hFileIO__initHandleFromCast(void *);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" void RefHandle__copyRetained_00309360(void *, void *);
extern "C" s32 adhoc__add0x10ToInput_00314920(s32);
extern "C" s32 func_002F70A0(s32, s32, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" void hFileIOHandle__destroy(void *, s32);

extern "C" void FileIO__open(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 *p_s4;
    s32 *p_s3;
    s32 v_s1;
    s32 v_s0;
    s32 *p_s1;
    s32 t1;
    s32 newVal;
    s32 oldVal;
    if (arg2 == 0x2) {
        hFileIO__initHandleFromCast(buf0);
        p_s4 = buf1;
        hString__initHandleFromCast(p_s4, arg3);
        p_s3 = buf2;
        RefHandle__copyRetained_00309360(p_s3, (char *)arg3 + 0x4);
        v_s1 = buf0[0];
        v_s0 = adhoc__add0x10ToInput_00314920(*p_s4);
        t1 = func_002F70A0(v_s1, v_s0, vcall_58((char *)(*p_s3)));
        p_s1 = buf3;
        adhoc__boxInt(p_s1, t1 != 0);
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
        RefHandle__destroy_00309378(p_s3, 0x2);
        hStringHandle__destroy(p_s4, 0x2);
        hFileIOHandle__destroy(buf0, 0x2);
    } else {
        adhoc__boxInt(buf0, 0);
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
    }
}
