#include "types.h"
struct runtime__writeWordAt0x3C_0060F878Layout {
    char pad0[0x3C];
    s32 unk3C;
};

extern "C" void runtime__writeWordAt0x3C_0060F878(struct runtime__writeWordAt0x3C_0060F878Layout *object, s32 value) {
    object->unk3C = value;
}
