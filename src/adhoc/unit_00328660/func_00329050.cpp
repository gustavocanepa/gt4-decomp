#include "types.h"

extern "C" void func_00576788(s32 arg0);
extern "C" void func_005767C0(s32 arg0);
extern "C" char *func_00328C60(char *arg0, s32 arg1);
extern "C" s32 func_00329530(void);
extern "C" void *func_00578CF0(int align, unsigned size);

struct Lock {
    s32 mutex;
    Lock(s32 m) : mutex(m) { func_00576788(mutex); }
    ~Lock() { func_005767C0(mutex); }
};

extern "C" char *func_00329050(char *arg0, s32 arg1)
{
    Lock lock((s32)arg0);
    if (*(s32 *)(arg0 + 0x40) != 0) {
        if (*(s32 *)(arg0 + 0x44) != 0) {
            return func_00328C60(arg0, arg1 + 0x10);
        }
    }
    char *s0 = (char *)func_00578CF0(0x10, arg1 + 0x10);
    *(s32 *)(s0 + 0xC) = func_00329530();
    s32 v1 = *(s32 *)(arg0 + 0x48) + 1;
    *(s32 *)(arg0 + 0x48) = v1;
    if ((unsigned int)*(s32 *)(arg0 + 0x4C) < (unsigned int)v1) {
        *(s32 *)(arg0 + 0x4C) = v1;
    }
    return s0 + 0x10;
}
