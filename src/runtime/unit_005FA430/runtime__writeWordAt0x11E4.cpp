#include "types.h"
struct runtime__writeWordAt0x11E4Layout {
    char pad0[0x11E4];
    s32 unk11E4;
};

extern "C" void runtime__writeWordAt0x11E4(struct runtime__writeWordAt0x11E4Layout *object, s32 value) {
    object->unk11E4 = value;
}
