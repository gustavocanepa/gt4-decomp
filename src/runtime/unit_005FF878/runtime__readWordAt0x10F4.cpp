#include "types.h"
struct runtime__readWordAt0x10F4Layout {
    char pad0[0x10F4];
    s32 unk10F4;
};

extern "C" s32 runtime__readWordAt0x10F4(struct runtime__readWordAt0x10F4Layout *object) {
    return object->unk10F4;
}
