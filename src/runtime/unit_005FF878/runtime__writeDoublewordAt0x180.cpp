#include "types.h"
struct runtime__writeDoublewordAt0x180Layout {
    char pad0[0x180];
    s64 unk180;
};

extern "C" void runtime__writeDoublewordAt0x180(struct runtime__writeDoublewordAt0x180Layout *object, s64 value) {
    object->unk180 = value;
}
