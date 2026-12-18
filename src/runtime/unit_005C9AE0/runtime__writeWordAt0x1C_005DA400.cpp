#include "types.h"
struct runtime__writeWordAt0x1C_005DA400Layout {
    char pad0[0x1C];
    s32 unk1C;
};

extern "C" void runtime__writeWordAt0x1C_005DA400(struct runtime__writeWordAt0x1C_005DA400Layout *object, s32 value) {
    object->unk1C = value;
}
