#include "types.h"
struct runtime__writeWordAt0x2C_00600480Layout {
    char pad0[0x2C];
    s32 unk2C;
};

extern "C" void runtime__writeWordAt0x2C_00600480(struct runtime__writeWordAt0x2C_00600480Layout *object, s32 value) {
    object->unk2C = value;
}
