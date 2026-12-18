/* Setter: stores one 32-bit value at +0x114. Same unit and pattern as engine__writeWordAt0x10C; field meaning unknown. */
#include "types.h"
struct engine__writeWordAt0x114Layout {
    char pad0[0x114];
    s32 unk114;
};
extern "C" void engine__writeWordAt0x114(struct engine__writeWordAt0x114Layout *self, s32 value) {
    self->unk114 = value;
}
