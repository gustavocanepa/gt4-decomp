#include "types.h"
struct runtime__writeHalfwordAt0x44Layout {
    char pad0[0x44];
    s16 unk44;
};

extern "C" void runtime__writeHalfwordAt0x44(struct runtime__writeHalfwordAt0x44Layout *object, s16 value) {
    object->unk44 = value;
}
