#include "types.h"
struct runtime__clearWordAt0xD34Layout {
    char pad0[0xD34];
    s32 unkD34;
};

extern "C" void runtime__clearWordAt0xD34(struct runtime__clearWordAt0xD34Layout *object) {
    object->unkD34 = 0;
}
