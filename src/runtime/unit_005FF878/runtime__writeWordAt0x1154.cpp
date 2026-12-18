#include "types.h"
struct runtime__writeWordAt0x1154Layout {
    char pad0[0x1154];
    s32 unk1154;
};

extern "C" void runtime__writeWordAt0x1154(struct runtime__writeWordAt0x1154Layout *object, s32 value) {
    object->unk1154 = value;
}
