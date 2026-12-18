#include "types.h"
struct runtime__writeWordAt0x180Layout {
    char pad0[0x180];
    s32 unk180;
};

extern "C" void runtime__writeWordAt0x180(struct runtime__writeWordAt0x180Layout *object, s32 value) {
    object->unk180 = value;
}
