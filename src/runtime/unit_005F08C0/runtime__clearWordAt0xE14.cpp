#include "types.h"
struct runtime__clearWordAt0xE14Layout {
    char pad0[0xE14];
    s32 unkE14;
};

extern "C" void runtime__clearWordAt0xE14(struct runtime__clearWordAt0xE14Layout *object) {
    object->unkE14 = 0;
}
