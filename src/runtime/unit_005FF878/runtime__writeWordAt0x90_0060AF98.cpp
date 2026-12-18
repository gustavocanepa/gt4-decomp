#include "types.h"
struct runtime__writeWordAt0x90_0060AF98Layout {
    char pad0[0x90];
    s32 unk90;
};

extern "C" void runtime__writeWordAt0x90_0060AF98(struct runtime__writeWordAt0x90_0060AF98Layout *object, s32 value) {
    object->unk90 = value;
}
