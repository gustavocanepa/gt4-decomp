#include "types.h"
struct runtime__writeWordAt0xC4_005DCBB0Layout {
    char pad0[0xC4];
    s32 unkC4;
};

extern "C" void runtime__writeWordAt0xC4_005DCBB0(struct runtime__writeWordAt0xC4_005DCBB0Layout *object, s32 value) {
    object->unkC4 = value;
}
