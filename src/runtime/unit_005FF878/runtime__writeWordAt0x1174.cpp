#include "types.h"
struct runtime__writeWordAt0x1174Layout {
    char pad0[0x1174];
    s32 unk1174;
};

extern "C" void runtime__writeWordAt0x1174(struct runtime__writeWordAt0x1174Layout *object, s32 value) {
    object->unk1174 = value;
}
