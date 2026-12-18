#include "types.h"

struct RefCounter;

struct VEntry_2E0 { s16 delta; s16 index; void *(*fn)(void *, void *); };
struct VObj_2E0 { char pad0[4]; VEntry_2E0 *vtbl; };

extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mNetConf__initHandleFromCast(void *arg0, void *arg1);
extern "C" u8 *adhoc__add0x10ToInput_00314920(u8 *arg0);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void mNetConfHandle__destroy(void *arg0, int arg1);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);

extern "C" void MNetConf__GetIfcStat(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s3;
    s32 *p_s1;
    char *obj;
    VEntry_2E0 *e;
    void *t1;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        hString__initHandleFromCast(buf0, arg3);
        p_s3 = buf2;
        mNetConf__initHandleFromCast(p_s3, arg1);
        obj = (char *)*p_s3;
        e = &((VObj_2E0 *)obj)->vtbl[92];
        obj = obj + e->delta;
        {
            u8 *r = adhoc__add0x10ToInput_00314920((u8 *)buf0[0]);
            t1 = e->fn(obj, r);
        }
        p_s1 = buf1;
        adhoc__boxInt(p_s1, t1);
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
        mNetConfHandle__destroy(p_s3, 0x2);
        hStringHandle__destroy(buf0, 0x2);
    }
}
