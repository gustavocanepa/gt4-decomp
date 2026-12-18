#include "types.h"
struct runtime__readWordAt0x3454Layout {
    char pad0[0x3454];
    s32 unk3454;
};

extern "C" s32 runtime__readWordAt0x3454(struct runtime__readWordAt0x3454Layout *object) {
    return object->unk3454;
}
