/* Setter: stores one 32-bit value into the field at +0x108 of the object. What the field means is unknown (purpose unknown). */
#include "types.h"
struct engine__writeWordAt0x108Layout {
    char pad0[0x108];
    s32 unk108;
};

extern "C" void engine__writeWordAt0x108(struct engine__writeWordAt0x108Layout *self, s32 value) {
    self->unk108 = value;
}
