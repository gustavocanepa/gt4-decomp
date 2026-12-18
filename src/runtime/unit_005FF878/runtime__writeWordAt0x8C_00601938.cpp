#include "types.h"
struct runtime__writeWordAt0x8C_00601938Layout {
    char pad0[0x8C];
    s32 unk8C;
};

extern "C" void runtime__writeWordAt0x8C_00601938(struct runtime__writeWordAt0x8C_00601938Layout *object, s32 value) {
    object->unk8C = value;
}
