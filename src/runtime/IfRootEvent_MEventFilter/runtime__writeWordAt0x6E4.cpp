#include "types.h"
struct runtime__writeWordAt0x6E4Layout {
    char pad0[0x6E4];
    s32 unk6E4;
};

extern "C" void runtime__writeWordAt0x6E4(struct runtime__writeWordAt0x6E4Layout *object, s32 value) {
    object->unk6E4 = value;
}
