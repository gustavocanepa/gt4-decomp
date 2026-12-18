#include "types.h"
struct runtime__readWordAt0x3FA8Layout {
    char pad0[0x3FA8];
    s32 unk3FA8;
};

extern "C" s32 runtime__readWordAt0x3FA8(struct runtime__readWordAt0x3FA8Layout *object) {
    return object->unk3FA8;
}
