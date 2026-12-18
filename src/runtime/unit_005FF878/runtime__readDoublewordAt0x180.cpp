#include "types.h"
struct runtime__readDoublewordAt0x180Layout {
    char pad0[0x180];
    s64 unk180;
};

extern "C" s64 runtime__readDoublewordAt0x180(struct runtime__readDoublewordAt0x180Layout *object) {
    return object->unk180;
}
