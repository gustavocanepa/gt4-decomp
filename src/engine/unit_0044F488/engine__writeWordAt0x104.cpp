/* Setter: stores one 32-bit value at +0x104 (the getter is engine__readWordAt0x104). Same unit and pattern as engine__writeWordAt0x10C; field meaning unknown. */
#include "types.h"
struct engine__writeWordAt0x104Layout {
    char pad0[0x104];
    s32 unk104;
};
extern "C" void engine__writeWordAt0x104(struct engine__writeWordAt0x104Layout *self, s32 value) {
    self->unk104 = value;
}
