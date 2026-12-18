#include "types.h"
struct runtime__writeWordAt0x2C_005E4098Layout {
    char pad0[0x2C];
    s32 unk2C;
};

extern "C" void runtime__writeWordAt0x2C_005E4098(struct runtime__writeWordAt0x2C_005E4098Layout *object, s32 value) {
    object->unk2C = value;
}
