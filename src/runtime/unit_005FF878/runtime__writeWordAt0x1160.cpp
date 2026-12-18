#include "types.h"
struct runtime__writeWordAt0x1160Layout {
    char pad0[0x1160];
    s32 unk1160;
};

extern "C" void runtime__writeWordAt0x1160(struct runtime__writeWordAt0x1160Layout *object, s32 value) {
    object->unk1160 = value;
}
