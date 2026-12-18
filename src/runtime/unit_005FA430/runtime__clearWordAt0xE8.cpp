#include "types.h"
struct runtime__clearWordAt0xE8Layout {
    char pad0[0xE8];
    s32 unkE8;
};

extern "C" void runtime__clearWordAt0xE8(struct runtime__clearWordAt0xE8Layout *object) {
    object->unkE8 = 0;
}
