#include "types.h"

extern "C" void acquireLock(void *a0);
extern "C" void releaseLock(void *a0);
extern "C" void func_0057CB00(void *a0, s32 a1);
extern "C" s32 *func_0057CC10(void *a0);

extern "C" s32 func_00503E70(char *arg0) {
    s32 sp[4];
    s32 var_s1 = 0;

    sp[0] = (s32)arg0;
    acquireLock(arg0);
    s32 *temp = func_0057CC10(arg0 + 0x30);
    if (temp != 0) {
        var_s1 = *temp;
        func_0057CB00(arg0 + 0x48, var_s1);
    }
    releaseLock((void *)sp[0]);
    return var_s1;
}
