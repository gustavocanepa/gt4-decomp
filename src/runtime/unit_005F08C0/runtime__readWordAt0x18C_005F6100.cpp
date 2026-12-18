#include "types.h"
struct runtime__readWordAt0x18C_005F6100Layout {
    char pad0[0x18C];
    s32 unk18C;
};

extern "C" s32 runtime__readWordAt0x18C_005F6100(struct runtime__readWordAt0x18C_005F6100Layout *object) {
    return object->unk18C;
}
