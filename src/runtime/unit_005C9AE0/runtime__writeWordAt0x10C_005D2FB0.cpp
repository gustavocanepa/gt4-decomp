#include "types.h"
struct runtime__writeWordAt0x10C_005D2FB0Layout {
    char pad0[0x10C];
    s32 unk10C;
};

extern "C" void runtime__writeWordAt0x10C_005D2FB0(struct runtime__writeWordAt0x10C_005D2FB0Layout *object, s32 value) {
    object->unk10C = value;
}
