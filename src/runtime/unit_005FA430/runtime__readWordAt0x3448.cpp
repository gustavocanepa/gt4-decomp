#include "types.h"
struct runtime__readWordAt0x3448Layout {
    char pad0[0x3448];
    s32 unk3448;
};

extern "C" s32 runtime__readWordAt0x3448(struct runtime__readWordAt0x3448Layout *object) {
    return object->unk3448;
}
