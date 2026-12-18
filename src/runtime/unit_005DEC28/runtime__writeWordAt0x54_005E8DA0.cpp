#include "types.h"
struct runtime__writeWordAt0x54_005E8DA0Layout {
    char pad0[0x54];
    s32 unk54;
};

extern "C" void runtime__writeWordAt0x54_005E8DA0(struct runtime__writeWordAt0x54_005E8DA0Layout *object, s32 value) {
    object->unk54 = value;
}
