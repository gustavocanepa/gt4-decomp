#include "types.h"
struct runtime__readWordAt0x30_005E7C28Layout {
    char pad0[0x30];
    s32 unk30;
};

extern "C" s32 runtime__readWordAt0x30_005E7C28(struct runtime__readWordAt0x30_005E7C28Layout *object) {
    return object->unk30;
}
