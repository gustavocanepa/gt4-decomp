/* Setter: stores one 32-bit value at +0x10C. Sits in unit_0044F488, the DRIVERSUPPORT_NAME (motorist parameter) unit, next to the
 * matching getter/setter pairs for +0x100..+0x114 (inferred from the unit); the meaning of the field is unknown. */
#include "types.h"
struct engine__writeWordAt0x10CLayout {
    char pad0[0x10C];
    s32 unk10C;
};
extern "C" void engine__writeWordAt0x10C(struct engine__writeWordAt0x10CLayout *self, s32 value) {
    self->unk10C = value;
}
