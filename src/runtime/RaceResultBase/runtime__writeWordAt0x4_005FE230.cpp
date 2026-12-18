#include "types.h"
struct runtime__writeWordAt0x4_005FE230Layout {
    char pad0[0x4];
    s32 unk4;
};

extern "C" void runtime__writeWordAt0x4_005FE230(struct runtime__writeWordAt0x4_005FE230Layout *object, s32 value) {
    object->unk4 = value;
}
