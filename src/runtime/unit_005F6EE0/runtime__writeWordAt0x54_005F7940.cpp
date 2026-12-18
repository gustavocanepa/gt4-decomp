#include "types.h"
struct runtime__writeWordAt0x54_005F7940Layout {
    char pad0[0x54];
    s32 unk54;
};

extern "C" void runtime__writeWordAt0x54_005F7940(struct runtime__writeWordAt0x54_005F7940Layout *object, s32 value) {
    object->unk54 = value;
}
