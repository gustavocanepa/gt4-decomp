#include "types.h"
struct runtime__readWordAt0x294Layout {
    char pad0[0x294];
    s32 unk294;
};

extern "C" s32 runtime__readWordAt0x294(struct runtime__readWordAt0x294Layout *object) {
    return object->unk294;
}
