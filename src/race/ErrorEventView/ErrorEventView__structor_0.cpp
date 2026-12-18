#include "types.h"

struct S003B7068 {
    char pad[0x18];
    void *unk18;
};

extern "C" char ErrorEventView__vtable[];
extern "C" s32 race__writeWordPairAt0x14And0x10(S003B7068 *arg0, s32 arg1, s32 arg2);

extern "C" s32 ErrorEventView__structor_0(S003B7068 *arg0) {
    arg0->unk18 = ErrorEventView__vtable;
    return race__writeWordPairAt0x14And0x10(arg0, 0x64, 0x64);
}
