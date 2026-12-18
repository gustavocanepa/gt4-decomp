#include "types.h"
struct runtime__writeWordAt0x1150Layout {
    char pad0[0x1150];
    s32 unk1150;
};

extern "C" void runtime__writeWordAt0x1150(struct runtime__writeWordAt0x1150Layout *object, s32 value) {
    object->unk1150 = value;
}
