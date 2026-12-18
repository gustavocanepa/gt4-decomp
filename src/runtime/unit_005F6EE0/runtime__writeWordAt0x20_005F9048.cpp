#include "types.h"
struct runtime__writeWordAt0x20_005F9048Layout {
    char pad0[0x20];
    s32 unk20;
};

extern "C" void runtime__writeWordAt0x20_005F9048(struct runtime__writeWordAt0x20_005F9048Layout *object, s32 value) {
    object->unk20 = value;
}
