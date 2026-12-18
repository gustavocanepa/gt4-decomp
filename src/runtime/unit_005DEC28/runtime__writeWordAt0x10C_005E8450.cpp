#include "types.h"
struct runtime__writeWordAt0x10C_005E8450Layout {
    char pad0[0x10C];
    s32 unk10C;
};

extern "C" void runtime__writeWordAt0x10C_005E8450(struct runtime__writeWordAt0x10C_005E8450Layout *object, s32 value) {
    object->unk10C = value;
}
