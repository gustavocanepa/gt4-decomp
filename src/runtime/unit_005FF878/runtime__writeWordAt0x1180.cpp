#include "types.h"
struct runtime__writeWordAt0x1180Layout {
    char pad0[0x1180];
    s32 unk1180;
};

extern "C" void runtime__writeWordAt0x1180(struct runtime__writeWordAt0x1180Layout *object, s32 value) {
    object->unk1180 = value;
}
