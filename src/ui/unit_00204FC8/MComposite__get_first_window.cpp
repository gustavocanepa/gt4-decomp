#include "types.h"

extern "C" void func_00204D30(void *arg0, int arg1);
extern "C" void func_00204D88(void *arg0, void *arg1);
extern "C" s32 func_00208308(s32 arg0);
extern "C" void func_00309348(s32 *arg0, s32 *arg1);
extern "C" void func_00309378(s32 *arg0, int arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MComposite__get_first_window(s32 *arg0, void *arg1) {
    s32 buf1[4];
    s32 buf0[4];
    s32 temp;
    s32 newVal;
    s32 oldVal;

    func_00204D88(buf1, arg1);
    s32 *ptemp = &temp;
    temp = func_00208308(buf1[0]);
    s32 *p0 = buf0;
    func_00309348(p0, ptemp);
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
    func_00309378(p0, 2);
    func_00204D30(buf1, 2);
}
