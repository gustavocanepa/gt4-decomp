#include "types.h"
struct runtime__writeWordAt0x104_005DA828Layout {
    char pad0[0x104];
    s32 unk104;
};

extern "C" void runtime__writeWordAt0x104_005DA828(struct runtime__writeWordAt0x104_005DA828Layout *object, s32 value) {
    object->unk104 = value;
}
