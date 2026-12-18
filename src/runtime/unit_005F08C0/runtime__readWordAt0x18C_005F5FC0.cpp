#include "types.h"
struct runtime__readWordAt0x18C_005F5FC0Layout {
    char pad0[0x18C];
    s32 unk18C;
};

extern "C" s32 runtime__readWordAt0x18C_005F5FC0(struct runtime__readWordAt0x18C_005F5FC0Layout *object) {
    return object->unk18C;
}
