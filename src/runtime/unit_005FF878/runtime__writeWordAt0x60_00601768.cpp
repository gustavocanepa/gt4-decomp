#include "types.h"
struct runtime__writeWordAt0x60_00601768Layout {
    char pad0[0x60];
    s32 unk60;
};

extern "C" void runtime__writeWordAt0x60_00601768(struct runtime__writeWordAt0x60_00601768Layout *object, s32 value) {
    object->unk60 = value;
}
