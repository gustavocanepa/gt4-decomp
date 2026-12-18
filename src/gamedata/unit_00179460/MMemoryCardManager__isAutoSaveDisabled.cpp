#include "types.h"

extern "C" void adhoc__boxInt(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void HInt__dtor(s32 *arg0, s32 arg1);
extern "C" s32 media__readWordFromGlobal0x618D78(s32 *);

extern "C" void MMemoryCardManager__isAutoSaveDisabled(s32 *arg0) {
    s32 buf[4];

    adhoc__boxInt(buf, media__readWordFromGlobal0x618D78(arg0) != 0);
    if (arg0 != buf) {
        s32 s0 = buf[0];
        if (s0 != 0) {
            RefCounter__retain(s0);
        }
        s32 temp_v0 = *arg0;
        if (temp_v0 != 0) {
            RefCounter__release(temp_v0);
        }
        *arg0 = s0;
    }
    HInt__dtor(buf, 2);
}
