#include "types.h"
struct runtime__writeWordAt0x94_006024E0Layout {
    char pad0[0x94];
    s32 unk94;
};

extern "C" void runtime__writeWordAt0x94_006024E0(struct runtime__writeWordAt0x94_006024E0Layout *object, s32 value) {
    object->unk94 = value;
}
