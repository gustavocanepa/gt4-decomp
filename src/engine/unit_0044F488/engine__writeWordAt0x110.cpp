/* Setter: stores one 32-bit value at +0x110. Same unit and pattern as engine__writeWordAt0x10C; field meaning unknown. */
#include "types.h"
struct engine__writeWordAt0x110Layout {
    char pad0[0x110];
    s32 unk110;
};
extern "C" void engine__writeWordAt0x110(struct engine__writeWordAt0x110Layout *self, s32 value) {
    self->unk110 = value;
}
