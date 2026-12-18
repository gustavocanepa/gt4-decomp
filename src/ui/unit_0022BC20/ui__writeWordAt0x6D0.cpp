#include "types.h"
struct ui__writeWordAt0x6D0Layout {
    char pad0[0x6D0];
    s32 unk6D0;
};

extern "C" void ui__writeWordAt0x6D0(struct ui__writeWordAt0x6D0Layout *object, s32 value) {
    object->unk6D0 = value;
}
