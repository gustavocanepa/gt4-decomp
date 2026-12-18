#include "types.h"
struct runtime__readWordAt0x15C_005DA7A8Layout {
    char pad0[0x15C];
    s32 unk15C;
};

extern "C" s32 runtime__readWordAt0x15C_005DA7A8(struct runtime__readWordAt0x15C_005DA7A8Layout *object) {
    return object->unk15C;
}
