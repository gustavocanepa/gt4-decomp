#include "types.h"
struct runtime__clearWordAt0x14Layout {
    char pad0[0x14];
    s32 unk14;
};

extern "C" void runtime__clearWordAt0x14(struct runtime__clearWordAt0x14Layout *object) {
    object->unk14 = 0;
}
