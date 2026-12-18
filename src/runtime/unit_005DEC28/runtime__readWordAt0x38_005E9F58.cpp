#include "types.h"
struct runtime__readWordAt0x38_005E9F58Layout {
    char pad0[0x38];
    s32 unk38;
};

extern "C" s32 runtime__readWordAt0x38_005E9F58(struct runtime__readWordAt0x38_005E9F58Layout *object) {
    return object->unk38;
}
