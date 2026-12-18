#include "types.h"
struct runtime__readWordAt0x64_00601770Layout {
    char pad0[0x64];
    s32 unk64;
};

extern "C" s32 runtime__readWordAt0x64_00601770(struct runtime__readWordAt0x64_00601770Layout *object) {
    return object->unk64;
}
