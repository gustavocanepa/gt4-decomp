#include "types.h"
struct runtime__clearWordAt0xB0Layout {
    char pad0[0xB0];
    s32 unkB0;
};

extern "C" void runtime__clearWordAt0xB0(struct runtime__clearWordAt0xB0Layout *object) {
    object->unkB0 = 0;
}
