#include "types.h"
struct runtime__clearWordAt0x98_0060A8D0Layout {
    char pad0[0x98];
    s32 unk98;
};

extern "C" void runtime__clearWordAt0x98_0060A8D0(struct runtime__clearWordAt0x98_0060A8D0Layout *object) {
    object->unk98 = 0;
}
