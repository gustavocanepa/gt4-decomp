#include "types.h"
struct runtime__writeWordAt0x188Layout {
    char pad0[0x188];
    s32 unk188;
};

extern "C" void runtime__writeWordAt0x188(struct runtime__writeWordAt0x188Layout *object, s32 value) {
    object->unk188 = value;
}
