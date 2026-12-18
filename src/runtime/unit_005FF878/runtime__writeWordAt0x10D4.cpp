#include "types.h"
struct runtime__writeWordAt0x10D4Layout {
    char pad0[0x10D4];
    s32 unk10D4;
};

extern "C" void runtime__writeWordAt0x10D4(struct runtime__writeWordAt0x10D4Layout *object, s32 value) {
    object->unk10D4 = value;
}
