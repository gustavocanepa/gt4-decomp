#include "types.h"
struct runtime__readWordAt0x7C_0060ADB0Layout {
    char pad0[0x7C];
    s32 unk7C;
};

extern "C" s32 runtime__readWordAt0x7C_0060ADB0(struct runtime__readWordAt0x7C_0060ADB0Layout *object) {
    return object->unk7C;
}
