#include "types.h"
struct runtime__clearWordAt0x2E0Layout {
    char pad0[0x2E0];
    s32 unk2E0;
};

extern "C" void runtime__clearWordAt0x2E0(struct runtime__clearWordAt0x2E0Layout *object) {
    object->unk2E0 = 0;
}
