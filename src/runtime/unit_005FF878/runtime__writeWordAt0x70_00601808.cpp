#include "types.h"
struct runtime__writeWordAt0x70_00601808Layout {
    char pad0[0x70];
    s32 unk70;
};

extern "C" void runtime__writeWordAt0x70_00601808(struct runtime__writeWordAt0x70_00601808Layout *object, s32 value) {
    object->unk70 = value;
}
