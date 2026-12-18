#include "types.h"
struct runtime__readWordAt0x30_005DF770Layout {
    char pad0[0x30];
    s32 unk30;
};

extern "C" s32 runtime__readWordAt0x30_005DF770(struct runtime__readWordAt0x30_005DF770Layout *object) {
    return object->unk30;
}
