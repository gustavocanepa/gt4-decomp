#include "types.h"
struct runtime__writeWordAt0xF8_005CD6A0Layout {
    char pad0[0xF8];
    s32 unkF8;
};

extern "C" void runtime__writeWordAt0xF8_005CD6A0(struct runtime__writeWordAt0xF8_005CD6A0Layout *object, s32 value) {
    object->unkF8 = value;
}
