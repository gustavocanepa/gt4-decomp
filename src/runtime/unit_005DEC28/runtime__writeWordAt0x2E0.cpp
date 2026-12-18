#include "types.h"
struct runtime__writeWordAt0x2E0Layout {
    char pad0[0x2E0];
    s32 unk2E0;
};

extern "C" void runtime__writeWordAt0x2E0(struct runtime__writeWordAt0x2E0Layout *object, s32 value) {
    object->unk2E0 = value;
}
