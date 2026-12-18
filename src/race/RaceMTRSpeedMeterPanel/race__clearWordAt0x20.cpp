#include "types.h"
struct race__clearWordAt0x20Layout {
    char pad0[0x20];
    s32 unk20;
};

extern "C" void race__clearWordAt0x20(struct race__clearWordAt0x20Layout *object) {
    object->unk20 = 0;
}
