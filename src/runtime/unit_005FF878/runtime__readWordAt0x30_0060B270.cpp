#include "types.h"
struct runtime__readWordAt0x30_0060B270Layout {
    char pad0[0x30];
    s32 unk30;
};

extern "C" s32 runtime__readWordAt0x30_0060B270(struct runtime__readWordAt0x30_0060B270Layout *object) {
    return object->unk30;
}
