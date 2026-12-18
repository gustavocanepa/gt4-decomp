#include "types.h"

struct RefCounter;
struct func_0042F4F0_arg0;

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}

extern "C" void mCalendar__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mCalendarHandle__destroy(void *arg0, s32 arg1);
extern "C" s32 func_0042F4F0(struct func_0042F4F0_arg0 *arg0);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void MCalendar__getElapsedDate(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 v_s1;
    s32 newVal;
    s32 oldVal;

    mCalendar__initHandleFromCast(buf0, arg1);
    v_s1 = *(s32 *)((char *)buf0[0] + 0x10);
    mCalendarHandle__destroy(buf0, 2);
    v_s1 = func_0042F4F0((struct func_0042F4F0_arg0 *)v_s1);
    if (arg2 > 0) {
        v_s1 = v_s1 % vcall_58((char *)(*(s32 *)(char *)arg3));
    }
    adhoc__boxInt(buf0, (void *)v_s1);
    if (arg0 != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(buf0, 2);
}
