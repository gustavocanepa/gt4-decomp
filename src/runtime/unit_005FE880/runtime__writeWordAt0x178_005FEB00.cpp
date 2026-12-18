#include "types.h"
struct runtime__writeWordAt0x178_005FEB00Layout {
    char pad0[0x178];
    s32 unk178;
};

extern "C" void runtime__writeWordAt0x178_005FEB00(struct runtime__writeWordAt0x178_005FEB00Layout *object, s32 value) {
    object->unk178 = value;
}
