#include "types.h"
struct runtime__writeWordAt0x968_005FB988Layout {
    char pad0[0x968];
    s32 unk968;
};

extern "C" void runtime__writeWordAt0x968_005FB988(struct runtime__writeWordAt0x968_005FB988Layout *object, s32 value) {
    object->unk968 = value;
}
