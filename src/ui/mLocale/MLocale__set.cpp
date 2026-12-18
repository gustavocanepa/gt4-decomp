#include "types.h"

extern char D_0069C0A8[];
extern u32 PDISTD__LOCALE[];

extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" u8 *adhoc__add0x10ToInput_00314920(u8 *);
extern "C" s32 func_0048EEB8(u32 *, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void hStringHandle__destroy(void *, s32);

extern "C" void MLocale__set(s32 *arg0, s32 arg1, void *arg2) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s1;
    s32 t1;
    s32 newVal;
    s32 oldVal;
    if (arg1 > 0) {
        hString__initHandleFromCast(buf0, arg2);
        void **pp = (void **)adhoc__add0x10ToInput_00314920((u8 *)buf0[0]);
        char *v1 = (char *)*pp;
        s32 len = *(s32 *)(v1 - 0x10);
        char *s;
        if (len == 0) {
            s = D_0069C0A8;
        } else {
            v1[len] = 0;
            s = (char *)*pp;
        }
        t1 = func_0048EEB8(PDISTD__LOCALE, (s32)s);
        p_s1 = buf1;
        adhoc__boxInt(p_s1, t1);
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
        hStringHandle__destroy(buf0, 0x2);
    }
}
