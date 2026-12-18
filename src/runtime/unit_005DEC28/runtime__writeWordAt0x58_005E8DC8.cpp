#include "types.h"
struct runtime__writeWordAt0x58_005E8DC8Layout {
    char pad0[0x58];
    s32 unk58;
};

extern "C" void runtime__writeWordAt0x58_005E8DC8(struct runtime__writeWordAt0x58_005E8DC8Layout *object, s32 value) {
    object->unk58 = value;
}
