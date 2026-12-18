#include "types.h"
struct runtime__writeWordAt0x1148Layout {
    char pad0[0x1148];
    s32 unk1148;
};

extern "C" void runtime__writeWordAt0x1148(struct runtime__writeWordAt0x1148Layout *object, s32 value) {
    object->unk1148 = value;
}
