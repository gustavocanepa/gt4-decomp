#include "types.h"
struct runtime__clearWordAt0x10Layout {
    char pad0[0x10];
    s32 unk10;
};

extern "C" void runtime__clearWordAt0x10(struct runtime__clearWordAt0x10Layout *object) {
    object->unk10 = 0;
}
