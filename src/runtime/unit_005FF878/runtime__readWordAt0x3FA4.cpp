#include "types.h"
struct runtime__readWordAt0x3FA4Layout {
    char pad0[0x3FA4];
    s32 unk3FA4;
};

extern "C" s32 runtime__readWordAt0x3FA4(struct runtime__readWordAt0x3FA4Layout *object) {
    return object->unk3FA4;
}
