/* Setter: stores one 32-bit value at +0x100 (the getter is engine__readWordAt0x100). Same unit and pattern as engine__writeWordAt0x10C; field meaning unknown. */
#include "types.h"
struct engine__writeWordAt0x100Layout {
    char pad0[0x100];
    s32 unk100;
};
extern "C" void engine__writeWordAt0x100(struct engine__writeWordAt0x100Layout *self, s32 value) {
    self->unk100 = value;
}
