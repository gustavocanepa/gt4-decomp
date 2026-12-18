#include "types.h"
struct runtime__writeWordAt0x144Layout {
    char pad0[0x144];
    s32 unk144;
};

extern "C" void runtime__writeWordAt0x144(struct runtime__writeWordAt0x144Layout *object, s32 value) {
    object->unk144 = value;
}
