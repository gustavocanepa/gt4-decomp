#include "types.h"
struct runtime__writeWordAt0x64_005FE168Layout {
    char pad0[0x64];
    s32 unk64;
};

extern "C" void runtime__writeWordAt0x64_005FE168(struct runtime__writeWordAt0x64_005FE168Layout *object, s32 value) {
    object->unk64 = value;
}
