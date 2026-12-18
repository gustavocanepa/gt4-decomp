#include "types.h"
struct runtime__readDoublewordAt0x78_00602D58Layout {
    char pad0[0x78];
    s64 unk78;
};

extern "C" s64 runtime__readDoublewordAt0x78_00602D58(struct runtime__readDoublewordAt0x78_00602D58Layout *object) {
    return object->unk78;
}
