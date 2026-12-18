/* compiler: ee-gcc2.96-no-strict-aliasing */
/**
 * UI component setup and event binding for mSliderBar.
 * Configures component state and dispatches virtual methods.
 */
#include "types.h"

struct StringRep {
    s32 length;
    s32 capacity;
    s32 refCount;
    s32 isStatic;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct AllocatorInfo {
    const char *allocatorName;
};

extern char D_0069CF88[];
extern "C" void func_0023FB80(void *);
extern "C" void ui__forwardSecondArgument(s32, void *);
extern "C" void mSoundHandle__destroy(void *, s32);
extern "C" void func_0057CE40(void *, s32);
extern "C" void func_002DF3A0(void *, void *, s32);
extern "C" void func_002306D0(void *, s32);
extern "C" void func_00231F60(void *, s32);

struct func_002DF7B0_arg0 {
    char pad0[0xF8];
    s32 unkF8;
    char padFC[0x10];
    s32 unk10C;
};

extern "C" void func_002DF7B0(s32 *arg0, void *arg1, s32 arg2) {
    s32 buf0[4];
    func_0023FB80(buf0);
    ui__forwardSecondArgument(buf0[0], &D_0069CF88);
    mSoundHandle__destroy(buf0, 0x2);
    if (arg2 != 0) {
        func_0057CE40((char *)arg0 + 0xcc, ((struct func_002DF7B0_arg0 *)arg0)->unkF8);
        func_002DF3A0(arg0, arg1, 0);
    }
    ((struct func_002DF7B0_arg0 *)arg0)->unk10C = 0;
    func_002306D0(arg1, 0x1);
    func_00231F60(arg1, 0);
}
