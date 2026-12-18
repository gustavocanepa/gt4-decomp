#include "types.h"
struct runtime__readWordAt0x11E8Layout {
    char pad0[0x11E8];
    s32 unk11E8;
};

extern "C" s32 runtime__readWordAt0x11E8(struct runtime__readWordAt0x11E8Layout *object) {
    return object->unk11E8;
}
