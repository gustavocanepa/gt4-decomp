#include "types.h"
struct runtime__readWordAt0x16B0Layout {
    char pad0[0x16B0];
    s32 unk16B0;
};

extern "C" s32 runtime__readWordAt0x16B0(struct runtime__readWordAt0x16B0Layout *object) {
    return object->unk16B0;
}
