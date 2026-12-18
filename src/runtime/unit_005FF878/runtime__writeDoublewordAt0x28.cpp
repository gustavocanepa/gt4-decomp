#include "types.h"
struct runtime__writeDoublewordAt0x28Layout {
    char pad0[0x28];
    s64 unk28;
};

extern "C" void runtime__writeDoublewordAt0x28(struct runtime__writeDoublewordAt0x28Layout *object, s64 value) {
    object->unk28 = value;
}
