#include "types.h"
struct runtime__readDoublewordAt0x28Layout {
    char pad0[0x28];
    s64 unk28;
};

extern "C" s64 runtime__readDoublewordAt0x28(struct runtime__readDoublewordAt0x28Layout *object) {
    return object->unk28;
}
