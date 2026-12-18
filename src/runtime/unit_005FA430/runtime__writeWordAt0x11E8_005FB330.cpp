#include "types.h"
struct runtime__writeWordAt0x11E8_005FB330Layout {
    char pad0[0x11E8];
    s32 unk11E8;
};

extern "C" void runtime__writeWordAt0x11E8_005FB330(struct runtime__writeWordAt0x11E8_005FB330Layout *object, s32 value) {
    object->unk11E8 = value;
}
