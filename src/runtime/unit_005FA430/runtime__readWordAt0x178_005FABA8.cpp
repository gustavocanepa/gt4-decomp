#include "types.h"
struct runtime__readWordAt0x178_005FABA8Layout {
    char pad0[0x178];
    s32 unk178;
};

extern "C" s32 runtime__readWordAt0x178_005FABA8(struct runtime__readWordAt0x178_005FABA8Layout *object) {
    return object->unk178;
}
