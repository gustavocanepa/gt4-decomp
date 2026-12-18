#include "types.h"
struct runtime__writeHalfwordAt0x32Layout {
    char pad0[0x32];
    s16 unk32;
};

extern "C" void runtime__writeHalfwordAt0x32(struct runtime__writeHalfwordAt0x32Layout *object, s16 value) {
    object->unk32 = value;
}
