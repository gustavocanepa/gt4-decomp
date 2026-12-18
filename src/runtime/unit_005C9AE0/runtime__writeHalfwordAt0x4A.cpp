#include "types.h"
struct runtime__writeHalfwordAt0x4ALayout {
    char pad0[0x4A];
    s16 unk4A;
};

extern "C" void runtime__writeHalfwordAt0x4A(struct runtime__writeHalfwordAt0x4ALayout *object, s16 value) {
    object->unk4A = value;
}
