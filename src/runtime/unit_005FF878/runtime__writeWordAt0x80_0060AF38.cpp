#include "types.h"
struct runtime__writeWordAt0x80_0060AF38Layout {
    char pad0[0x80];
    s32 unk80;
};

extern "C" void runtime__writeWordAt0x80_0060AF38(struct runtime__writeWordAt0x80_0060AF38Layout *object, s32 value) {
    object->unk80 = value;
}
