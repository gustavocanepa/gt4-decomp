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

extern "C" void mNetwork__initHandleFromCast(void *);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void online__passAddress0x645570AsArg0_001F1558(s32, s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mNetworkHandle__destroy(void *, s32);

extern "C" void MNetwork__inLobby(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s1;
    s32 v_s0;
    mNetwork__initHandleFromCast(buf0);
    p_s1 = buf1;
    hInt__initHandleFromCast(p_s1, arg3);
    v_s0 = buf0[0];
    online__passAddress0x645570AsArg0_001F1558(v_s0, ((unsigned)(adhoc__readWordAt0x10_002FE250(*p_s1) ^ 0x1) < 0x1));
    HInt__dtor(p_s1, 0x2);
    mNetworkHandle__destroy(buf0, 0x2);
}
