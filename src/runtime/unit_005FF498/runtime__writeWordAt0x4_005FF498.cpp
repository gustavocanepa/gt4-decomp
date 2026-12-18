#include "types.h"
struct runtime__writeWordAt0x4_005FF498Layout {
    char pad0[0x4];
    s32 unk4;
};

extern "C" void runtime__writeWordAt0x4_005FF498(struct runtime__writeWordAt0x4_005FF498Layout *object, s32 value) {
    object->unk4 = value;
}
