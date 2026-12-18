#include "types.h"
struct runtime__writeWordAt0x10C4Layout {
    char pad0[0x10C4];
    s32 unk10C4;
};

extern "C" void runtime__writeWordAt0x10C4(struct runtime__writeWordAt0x10C4Layout *object, s32 value) {
    object->unk10C4 = value;
}
