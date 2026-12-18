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

extern "C" void *func_00192A58(void *arg0, void *arg1);
extern "C" void adhoc__boxFloat(void *arg0, f32 fparg0);
extern "C" void func_00192A00(void *arg0, s32 arg1);
extern "C" void HFloat__dtor(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

extern "C" void MPhotoMapWindow__get_view_angle(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    p_s2 = buf1;
    func_00192A58(p_s2, arg1);
    adhoc__boxFloat(buf0, (f32)(s32)*(f32 *)((char *)*p_s2 + 0xF4));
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
    HFloat__dtor(buf0, 0x2);
    func_00192A00(p_s2, 0x2);
}
