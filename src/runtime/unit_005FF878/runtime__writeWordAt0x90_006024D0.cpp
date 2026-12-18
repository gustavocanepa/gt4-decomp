#include "types.h"
struct runtime__writeWordAt0x90_006024D0Layout {
    char pad0[0x90];
    s32 unk90;
};

extern "C" void runtime__writeWordAt0x90_006024D0(struct runtime__writeWordAt0x90_006024D0Layout *object, s32 value) {
    object->unk90 = value;
}
