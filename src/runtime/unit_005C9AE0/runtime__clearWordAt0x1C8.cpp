#include "types.h"
struct runtime__clearWordAt0x1C8Layout {
    char pad0[0x1C8];
    s32 unk1C8;
};

extern "C" void runtime__clearWordAt0x1C8(struct runtime__clearWordAt0x1C8Layout *object) {
    object->unk1C8 = 0;
}
