#include "types.h"
struct runtime__writeWordAt0xC8_005DCBC0Layout {
    char pad0[0xC8];
    s32 unkC8;
};

extern "C" void runtime__writeWordAt0xC8_005DCBC0(struct runtime__writeWordAt0xC8_005DCBC0Layout *object, s32 value) {
    object->unkC8 = value;
}
