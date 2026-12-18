#include "types.h"
struct runtime__writeWordAt0xFB8Layout {
    char pad0[0xFB8];
    s32 unkFB8;
};

extern "C" void runtime__writeWordAt0xFB8(struct runtime__writeWordAt0xFB8Layout *object, s32 value) {
    object->unkFB8 = value;
}
