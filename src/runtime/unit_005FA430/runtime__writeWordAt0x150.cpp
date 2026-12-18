#include "types.h"
struct runtime__writeWordAt0x150Layout {
    char pad0[0x150];
    s32 unk150;
};

extern "C" void runtime__writeWordAt0x150(struct runtime__writeWordAt0x150Layout *object, s32 value) {
    object->unk150 = value;
}
