#include "types.h"
struct runtime__writeWordAt0x24_005EE248Layout {
    char pad0[0x24];
    s32 unk24;
};

extern "C" void runtime__writeWordAt0x24_005EE248(struct runtime__writeWordAt0x24_005EE248Layout *object, s32 value) {
    object->unk24 = value;
}
