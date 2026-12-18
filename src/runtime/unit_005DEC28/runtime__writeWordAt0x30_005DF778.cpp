#include "types.h"
struct runtime__writeWordAt0x30_005DF778Layout {
    char pad0[0x30];
    s32 unk30;
};

extern "C" void runtime__writeWordAt0x30_005DF778(struct runtime__writeWordAt0x30_005DF778Layout *object, s32 value) {
    object->unk30 = value;
}
