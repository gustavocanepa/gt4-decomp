#include "types.h"
struct runtime__writeWordAt0xD60Layout {
    char pad0[0xD60];
    s32 unkD60;
};

extern "C" void runtime__writeWordAt0xD60(struct runtime__writeWordAt0xD60Layout *object, s32 value) {
    object->unkD60 = value;
}
