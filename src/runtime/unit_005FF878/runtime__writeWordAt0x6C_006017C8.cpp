#include "types.h"
struct runtime__writeWordAt0x6C_006017C8Layout {
    char pad0[0x6C];
    s32 unk6C;
};

extern "C" void runtime__writeWordAt0x6C_006017C8(struct runtime__writeWordAt0x6C_006017C8Layout *object, s32 value) {
    object->unk6C = value;
}
