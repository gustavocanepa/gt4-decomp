#include "types.h"
struct runtime__writeWordAt0x3C_005D2EB0Layout {
    char pad0[0x3C];
    s32 unk3C;
};

extern "C" void runtime__writeWordAt0x3C_005D2EB0(struct runtime__writeWordAt0x3C_005D2EB0Layout *object, s32 value) {
    object->unk3C = value;
}
