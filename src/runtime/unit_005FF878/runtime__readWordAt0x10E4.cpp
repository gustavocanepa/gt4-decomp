#include "types.h"
struct runtime__readWordAt0x10E4Layout {
    char pad0[0x10E4];
    s32 unk10E4;
};

extern "C" s32 runtime__readWordAt0x10E4(struct runtime__readWordAt0x10E4Layout *object) {
    return object->unk10E4;
}
