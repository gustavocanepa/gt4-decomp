#include "types.h"
struct runtime__writeWordAt0xCD4Layout {
    char pad0[0xCD4];
    s32 unkCD4;
};

extern "C" void runtime__writeWordAt0xCD4(struct runtime__writeWordAt0xCD4Layout *object, s32 value) {
    object->unkCD4 = value;
}
