#include "types.h"
struct runtime__readWordAt0x3444Layout {
    char pad0[0x3444];
    s32 unk3444;
};

extern "C" s32 runtime__readWordAt0x3444(struct runtime__readWordAt0x3444Layout *object) {
    return object->unk3444;
}
