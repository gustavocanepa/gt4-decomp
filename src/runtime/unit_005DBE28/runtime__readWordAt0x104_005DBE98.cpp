#include "types.h"
struct runtime__readWordAt0x104_005DBE98Layout {
    char pad0[0x104];
    s32 unk104;
};

extern "C" s32 runtime__readWordAt0x104_005DBE98(struct runtime__readWordAt0x104_005DBE98Layout *object) {
    return object->unk104;
}
