#include "types.h"
struct runtime__readDoublewordAt0x40Layout {
    char pad0[0x40];
    s64 unk40;
};

extern "C" s64 runtime__readDoublewordAt0x40(struct runtime__readDoublewordAt0x40Layout *object) {
    return object->unk40;
}
