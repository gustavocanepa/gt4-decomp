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

struct VEntry_2E8 { s16 delta; s16 index; void *(*fn)(void *, void *); };
struct VObj_2E8 { char pad0[4]; char *vtbl; };

extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mNetConf__initHandleFromCast(void *arg0, void *arg1);
extern "C" u8 *adhoc__add0x10ToInput_00314920(u8 *arg0);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" void mNetConfHandle__destroy(void *arg0, s32 arg1);
extern "C" void hStringHandle__destroy(void *arg0, s32 arg1);

extern "C" void MNetConf__IsValidIfType(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s3;
    void *t1;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        hString__initHandleFromCast(buf0, arg3);
        p_s3 = buf2;
        mNetConf__initHandleFromCast(p_s3, arg1);
        {
            char *obj = (char *)*p_s3;
            VEntry_2E8 *e = (VEntry_2E8 *)(((VObj_2E8 *)obj)->vtbl + 0x2E8);
            obj = obj + e->delta;
            void *r = adhoc__add0x10ToInput_00314920((u8 *)buf0[0]);
            t1 = e->fn(obj, r);
        }
        s32 *p_s1 = buf1;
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
        mNetConfHandle__destroy(p_s3, 0x2);
        hStringHandle__destroy(buf0, 0x2);
    }
}
