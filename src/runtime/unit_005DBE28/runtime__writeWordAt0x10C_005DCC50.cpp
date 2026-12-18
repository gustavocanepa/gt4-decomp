#include "types.h"
struct runtime__writeWordAt0x10C_005DCC50Layout {
    char pad0[0x10C];
    s32 unk10C;
};

extern "C" void runtime__writeWordAt0x10C_005DCC50(struct runtime__writeWordAt0x10C_005DCC50Layout *object, s32 value) {
    object->unk10C = value;
}
