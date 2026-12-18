#include "types.h"
struct runtime__readWordAt0x11E4Layout {
    char pad0[0x11E4];
    s32 unk11E4;
};

extern "C" s32 runtime__readWordAt0x11E4(struct runtime__readWordAt0x11E4Layout *object) {
    return object->unk11E4;
}
