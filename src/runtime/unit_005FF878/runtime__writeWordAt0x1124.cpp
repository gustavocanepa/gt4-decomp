#include "types.h"
struct runtime__writeWordAt0x1124Layout {
    char pad0[0x1124];
    s32 unk1124;
};

extern "C" void runtime__writeWordAt0x1124(struct runtime__writeWordAt0x1124Layout *object, s32 value) {
    object->unk1124 = value;
}
