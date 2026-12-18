#include "types.h"
struct runtime__writeWordAt0x94_0060AFA0Layout {
    char pad0[0x94];
    s32 unk94;
};

extern "C" void runtime__writeWordAt0x94_0060AFA0(struct runtime__writeWordAt0x94_0060AFA0Layout *object, s32 value) {
    object->unk94 = value;
}
