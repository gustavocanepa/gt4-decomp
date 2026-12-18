#include "types.h"
struct runtime__writeWordAt0x6E0Layout {
    char pad0[0x6E0];
    s32 unk6E0;
};

extern "C" void runtime__writeWordAt0x6E0(struct runtime__writeWordAt0x6E0Layout *object, s32 value) {
    object->unk6E0 = value;
}
