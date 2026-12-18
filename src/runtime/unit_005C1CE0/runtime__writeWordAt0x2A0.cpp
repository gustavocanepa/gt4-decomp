#include "types.h"
struct runtime__writeWordAt0x2A0Layout {
    char pad0[0x2A0];
    s32 unk2A0;
};

extern "C" void runtime__writeWordAt0x2A0(struct runtime__writeWordAt0x2A0Layout *object, s32 value) {
    object->unk2A0 = value;
}
