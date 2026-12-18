#include "types.h"
struct runtime__writeWordAt0x10E4Layout {
    char pad0[0x10E4];
    s32 unk10E4;
};

extern "C" void runtime__writeWordAt0x10E4(struct runtime__writeWordAt0x10E4Layout *object, s32 value) {
    object->unk10E4 = value;
}
