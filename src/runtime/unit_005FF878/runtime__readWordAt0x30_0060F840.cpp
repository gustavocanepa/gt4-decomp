#include "types.h"
struct runtime__readWordAt0x30_0060F840Layout {
    char pad0[0x30];
    s32 unk30;
};

extern "C" s32 runtime__readWordAt0x30_0060F840(struct runtime__readWordAt0x30_0060F840Layout *object) {
    return object->unk30;
}
