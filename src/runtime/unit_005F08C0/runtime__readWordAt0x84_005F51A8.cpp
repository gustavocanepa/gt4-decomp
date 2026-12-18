#include "types.h"
struct runtime__readWordAt0x84_005F51A8Layout {
    char pad0[0x84];
    s32 unk84;
};

extern "C" s32 runtime__readWordAt0x84_005F51A8(struct runtime__readWordAt0x84_005F51A8Layout *object) {
    return object->unk84;
}
