#include "types.h"
struct runtime__writeWordAt0xA64Layout {
    char pad0[0xA64];
    s32 unkA64;
};

extern "C" void runtime__writeWordAt0xA64(struct runtime__writeWordAt0xA64Layout *object, s32 value) {
    object->unkA64 = value;
}
