#include "types.h"
struct runtime__readWordAt0x10C4Layout {
    char pad0[0x10C4];
    s32 unk10C4;
};

extern "C" s32 runtime__readWordAt0x10C4(struct runtime__readWordAt0x10C4Layout *object) {
    return object->unk10C4;
}
