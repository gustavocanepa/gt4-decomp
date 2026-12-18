#include "types.h"
struct runtime__readWordAt0x48_005F4BB8Layout {
    char pad0[0x48];
    s32 unk48;
};

extern "C" s32 runtime__readWordAt0x48_005F4BB8(struct runtime__readWordAt0x48_005F4BB8Layout *object) {
    return object->unk48;
}
