#include "types.h"
struct runtime__writeWordAt0x2888Layout {
    char pad0[0x2888];
    s32 unk2888;
};

extern "C" void runtime__writeWordAt0x2888(struct runtime__writeWordAt0x2888Layout *object, s32 value) {
    object->unk2888 = value;
}
