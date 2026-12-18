#include "types.h"
struct runtime__writeWordAt0x1120Layout {
    char pad0[0x1120];
    s32 unk1120;
};

extern "C" void runtime__writeWordAt0x1120(struct runtime__writeWordAt0x1120Layout *object, s32 value) {
    object->unk1120 = value;
}
