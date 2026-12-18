#include "types.h"
struct ui__writeWordAt0xC0_00238F60Layout {
    char pad0[0xC0];
    s32 unkC0;
};

extern "C" void ui__writeWordAt0xC0_00238F60(struct ui__writeWordAt0xC0_00238F60Layout *object, s32 value) {
    object->unkC0 = value;
}
