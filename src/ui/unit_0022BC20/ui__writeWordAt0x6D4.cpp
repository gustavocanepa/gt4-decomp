#include "types.h"
struct ui__writeWordAt0x6D4Layout {
    char pad0[0x6D4];
    s32 unk6D4;
};

extern "C" void ui__writeWordAt0x6D4(struct ui__writeWordAt0x6D4Layout *object, s32 value) {
    object->unk6D4 = value;
}
