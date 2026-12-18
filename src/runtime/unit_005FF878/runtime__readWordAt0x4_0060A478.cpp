#include "types.h"
struct runtime__readWordAt0x4_0060A478Layout {
    char pad0[0x4];
    s32 unk4;
};

extern "C" s32 runtime__readWordAt0x4_0060A478(struct runtime__readWordAt0x4_0060A478Layout *object) {
    return object->unk4;
}
