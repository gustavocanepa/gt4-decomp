#include "types.h"
struct runtime__writeWordAt0x2C_005FBEA8Layout {
    char pad0[0x2C];
    s32 unk2C;
};

extern "C" void runtime__writeWordAt0x2C_005FBEA8(struct runtime__writeWordAt0x2C_005FBEA8Layout *object, s32 value) {
    object->unk2C = value;
}
