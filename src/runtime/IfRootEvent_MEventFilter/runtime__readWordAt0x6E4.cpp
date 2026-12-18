#include "types.h"
struct runtime__readWordAt0x6E4Layout {
    char pad0[0x6E4];
    s32 unk6E4;
};

extern "C" s32 runtime__readWordAt0x6E4(struct runtime__readWordAt0x6E4Layout *object) {
    return object->unk6E4;
}
