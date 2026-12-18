#include "types.h"
struct runtime__readWordAt0x88_006018F0Layout {
    char pad0[0x88];
    s32 unk88;
};

extern "C" s32 runtime__readWordAt0x88_006018F0(struct runtime__readWordAt0x88_006018F0Layout *object) {
    return object->unk88;
}
