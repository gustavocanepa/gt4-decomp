#include "types.h"
struct runtime__writeWordAt0x14_005F73A0Layout {
    char pad0[0x14];
    s32 unk14;
};

extern "C" void runtime__writeWordAt0x14_005F73A0(struct runtime__writeWordAt0x14_005F73A0Layout *object, s32 value) {
    object->unk14 = value;
}
