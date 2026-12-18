#include "types.h"
struct runtime__writeWordAt0x970Layout {
    char pad0[0x970];
    s32 unk970;
};

extern "C" void runtime__writeWordAt0x970(struct runtime__writeWordAt0x970Layout *object, s32 value) {
    object->unk970 = value;
}
