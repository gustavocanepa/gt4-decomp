#include "types.h"
struct ui__writeWordAt0x58Layout {
    char pad0[0x58];
    s32 unk58;
};

extern "C" void ui__writeWordAt0x58(struct ui__writeWordAt0x58Layout *object, s32 value) {
    object->unk58 = value;
}
