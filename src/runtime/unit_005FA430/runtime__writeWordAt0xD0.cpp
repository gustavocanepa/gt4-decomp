#include "types.h"
struct runtime__writeWordAt0xD0Layout {
    char pad0[0xD0];
    s32 unkD0;
};

extern "C" void runtime__writeWordAt0xD0(struct runtime__writeWordAt0xD0Layout *object, s32 value) {
    object->unkD0 = value;
}
