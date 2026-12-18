#include "types.h"
struct runtime__clearWordAt0x70Layout {
    char pad0[0x70];
    s32 unk70;
};

extern "C" void runtime__clearWordAt0x70(struct runtime__clearWordAt0x70Layout *object) {
    object->unk70 = 0;
}
