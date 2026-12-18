#include "types.h"
struct runtime__writeDoublewordAt0x2C0Layout {
    char pad0[0x2C0];
    s64 unk2C0;
};

extern "C" void runtime__writeDoublewordAt0x2C0(struct runtime__writeDoublewordAt0x2C0Layout *object, s64 value) {
    object->unk2C0 = value;
}
