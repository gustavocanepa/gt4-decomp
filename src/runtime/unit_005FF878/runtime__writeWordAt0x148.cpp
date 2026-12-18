#include "types.h"
struct runtime__writeWordAt0x148Layout {
    char pad0[0x148];
    s32 unk148;
};

extern "C" void runtime__writeWordAt0x148(struct runtime__writeWordAt0x148Layout *object, s32 value) {
    object->unk148 = value;
}
