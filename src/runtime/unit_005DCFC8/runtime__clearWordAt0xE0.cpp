#include "types.h"
struct runtime__clearWordAt0xE0Layout {
    char pad0[0xE0];
    s32 unkE0;
};

extern "C" void runtime__clearWordAt0xE0(struct runtime__clearWordAt0xE0Layout *object) {
    object->unkE0 = 0;
}
