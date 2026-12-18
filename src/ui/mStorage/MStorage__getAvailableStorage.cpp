#include "types.h"

extern "C" void func_002406E0(void *buf);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void mStorageHandle__destroy(void *buf, s32 arg1);

extern "C" void MStorage__getAvailableStorage(s32 *arg0) {
    s32 buf[4];

    func_002406E0(buf);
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
    mStorageHandle__destroy(buf, 2);
}
