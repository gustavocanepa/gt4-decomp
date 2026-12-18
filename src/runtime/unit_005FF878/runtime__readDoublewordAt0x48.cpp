#include "types.h"
struct runtime__readDoublewordAt0x48Layout {
    char pad0[0x48];
    s64 unk48;
};

extern "C" s64 runtime__readDoublewordAt0x48(struct runtime__readDoublewordAt0x48Layout *object) {
    return object->unk48;
}
