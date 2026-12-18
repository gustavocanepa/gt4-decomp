#include "types.h"
struct runtime__writeWordAt0x1178Layout {
    char pad0[0x1178];
    s32 unk1178;
};

extern "C" void runtime__writeWordAt0x1178(struct runtime__writeWordAt0x1178Layout *object, s32 value) {
    object->unk1178 = value;
}
