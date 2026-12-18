#include "types.h"
struct runtime__writeWordAt0x90_0060A900Layout {
    char pad0[0x90];
    s32 unk90;
};

extern "C" void runtime__writeWordAt0x90_0060A900(struct runtime__writeWordAt0x90_0060A900Layout *object, s32 value) {
    object->unk90 = value;
}
