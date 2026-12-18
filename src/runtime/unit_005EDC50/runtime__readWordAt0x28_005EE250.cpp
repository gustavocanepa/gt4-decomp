#include "types.h"
struct runtime__readWordAt0x28_005EE250Layout {
    char pad0[0x28];
    s32 unk28;
};

extern "C" s32 runtime__readWordAt0x28_005EE250(struct runtime__readWordAt0x28_005EE250Layout *object) {
    return object->unk28;
}
