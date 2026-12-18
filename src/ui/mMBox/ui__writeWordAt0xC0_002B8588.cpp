#include "types.h"
struct ui__writeWordAt0xC0_002B8588Layout {
    char pad0[0xC0];
    s32 unkC0;
};

extern "C" void ui__writeWordAt0xC0_002B8588(struct ui__writeWordAt0xC0_002B8588Layout *object, s32 value) {
    object->unkC0 = value;
}
