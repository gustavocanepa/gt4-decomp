#include "types.h"
struct runtime__writeWordAt0x11E8_005FADC8Layout {
    char pad0[0x11E8];
    s32 unk11E8;
};

extern "C" void runtime__writeWordAt0x11E8_005FADC8(struct runtime__writeWordAt0x11E8_005FADC8Layout *object, s32 value) {
    object->unk11E8 = value;
}
