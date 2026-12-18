#include "types.h"
struct runtime__readDoublewordAt0x78_005FBB18Layout {
    char pad0[0x78];
    s64 unk78;
};

extern "C" s64 runtime__readDoublewordAt0x78_005FBB18(struct runtime__readDoublewordAt0x78_005FBB18Layout *object) {
    return object->unk78;
}
