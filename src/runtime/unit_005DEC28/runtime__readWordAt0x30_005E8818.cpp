#include "types.h"
struct runtime__readWordAt0x30_005E8818Layout {
    char pad0[0x30];
    s32 unk30;
};

extern "C" s32 runtime__readWordAt0x30_005E8818(struct runtime__readWordAt0x30_005E8818Layout *object) {
    return object->unk30;
}
