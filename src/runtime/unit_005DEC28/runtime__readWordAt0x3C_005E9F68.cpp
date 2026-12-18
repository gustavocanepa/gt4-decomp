#include "types.h"
struct runtime__readWordAt0x3C_005E9F68Layout {
    char pad0[0x3C];
    s32 unk3C;
};

extern "C" s32 runtime__readWordAt0x3C_005E9F68(struct runtime__readWordAt0x3C_005E9F68Layout *object) {
    return object->unk3C;
}
