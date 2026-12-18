#include "types.h"
struct runtime__readWordAt0x10D4Layout {
    char pad0[0x10D4];
    s32 unk10D4;
};

extern "C" s32 runtime__readWordAt0x10D4(struct runtime__readWordAt0x10D4Layout *object) {
    return object->unk10D4;
}
