#include "types.h"

extern "C" void func_0028E378(void *arg0, int arg1);
extern "C" void func_0028E3D0(void *arg0, void *arg1);
extern "C" s32 func_0028EA08(s32 arg0);
extern "C" void func_0022AC98(s32 *arg0, s32 *arg1);
extern "C" void func_0022ACC8(s32 *arg0, int arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MEvent__get_context(s32 *arg0, void *arg1) {
    s32 buf1[4];
    s32 buf0[4];
    s32 temp;
    s32 newVal;
    s32 oldVal;

    func_0028E3D0(buf1, arg1);
    s32 *ptemp = &temp;
    temp = func_0028EA08(buf1[0]);
    s32 *p0 = buf0;
    func_0022AC98(p0, ptemp);
    if (arg0 != p0) {
        newVal = *p0;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    func_0022ACC8(p0, 2);
    func_0028E378(buf1, 2);
}
