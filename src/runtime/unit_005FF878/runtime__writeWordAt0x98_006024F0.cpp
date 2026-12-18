#include "types.h"
struct runtime__writeWordAt0x98_006024F0Layout {
    char pad0[0x98];
    s32 unk98;
};

extern "C" void runtime__writeWordAt0x98_006024F0(struct runtime__writeWordAt0x98_006024F0Layout *object, s32 value) {
    object->unk98 = value;
}
