#include "types.h"
struct runtime__readWordAt0x128_005DD7C0Layout {
    char pad0[0x128];
    s32 unk128;
};

extern "C" s32 runtime__readWordAt0x128_005DD7C0(struct runtime__readWordAt0x128_005DD7C0Layout *object) {
    return object->unk128;
}
