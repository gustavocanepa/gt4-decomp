#include "types.h"

extern "C" void func_0028BD50(void *arg0, int arg1);
extern "C" void func_0028BDA8(void *arg0, void *arg1);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" s32 func_0032EE68(char *arg0);

extern "C" void MDnas__RequestAuthorization(s32 *arg0, void *arg1) {
    s32 buf0[4];
    char *buf1[4];
    char **p1 = buf1;
    s32 newVal;
    s32 oldVal;
    func_0028BDA8(p1, arg1);
    adhoc__boxInt(buf0, func_0032EE68(*p1 + 0x10) != 0);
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
    HInt__dtor(buf0, 2);
    func_0028BD50(p1, 2);
}
