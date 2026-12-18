#include "types.h"
struct runtime__readWordAt0x14_005DF748Layout {
    char pad0[0x14];
    s32 unk14;
};

extern "C" s32 runtime__readWordAt0x14_005DF748(struct runtime__readWordAt0x14_005DF748Layout *object) {
    return object->unk14;
}
