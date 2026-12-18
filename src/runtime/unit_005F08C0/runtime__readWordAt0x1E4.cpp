#include "types.h"
struct runtime__readWordAt0x1E4Layout {
    char pad0[0x1E4];
    s32 unk1E4;
};

extern "C" s32 runtime__readWordAt0x1E4(struct runtime__readWordAt0x1E4Layout *object) {
    return object->unk1E4;
}
