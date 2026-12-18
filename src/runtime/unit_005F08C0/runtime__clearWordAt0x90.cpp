#include "types.h"
struct runtime__clearWordAt0x90Layout {
    char pad0[0x90];
    s32 unk90;
};

extern "C" void runtime__clearWordAt0x90(struct runtime__clearWordAt0x90Layout *object) {
    object->unk90 = 0;
}
