#include "types.h"

struct Obj {
    char pad0[0xA3];
    u8 b;
};

extern "C" void func_001A0AF8(void *arg0, int arg1);
extern "C" void func_001A0B50(void *arg0);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MRaceData__getNeedPrice(s32 *arg0) {
    s32 sp[4];
    s32 sp10[4];
    s32 *p1;
    s32 temp_a0;
    s32 temp_s0;
    s32 k;
    s32 v;

    func_001A0B50(sp);
    k = 0x2710;
    v = ((Obj *)sp[0])->b * k;
    p1 = sp10;
    adhoc__boxInt(p1, (void *)v);
    if (arg0 != p1) {
        temp_s0 = *p1;
        if (temp_s0 != 0) {
            RefCounter__retain(temp_s0);
        }
        temp_a0 = *arg0;
        if (temp_a0 != 0) {
            RefCounter__release(temp_a0);
        }
        *arg0 = temp_s0;
    }
    HInt__dtor(p1, 2);
    func_001A0AF8(sp, 2);
}
