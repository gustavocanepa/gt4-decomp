#include "types.h"
struct runtime__writeWordAt0x10D8Layout {
    char pad0[0x10D8];
    s32 unk10D8;
};

extern "C" void runtime__writeWordAt0x10D8(struct runtime__writeWordAt0x10D8Layout *object, s32 value) {
    object->unk10D8 = value;
}
