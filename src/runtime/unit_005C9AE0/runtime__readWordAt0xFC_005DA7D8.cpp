#include "types.h"
struct runtime__readWordAt0xFC_005DA7D8Layout {
    char pad0[0xFC];
    s32 unkFC;
};

extern "C" s32 runtime__readWordAt0xFC_005DA7D8(struct runtime__readWordAt0xFC_005DA7D8Layout *object) {
    return object->unkFC;
}
