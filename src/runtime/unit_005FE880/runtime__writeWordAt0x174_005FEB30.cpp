#include "types.h"
struct runtime__writeWordAt0x174_005FEB30Layout {
    char pad0[0x174];
    s32 unk174;
};

extern "C" void runtime__writeWordAt0x174_005FEB30(struct runtime__writeWordAt0x174_005FEB30Layout *object, s32 value) {
    object->unk174 = value;
}
