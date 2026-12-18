#include "types.h"
struct runtime__readWordAt0x1670Layout {
    char pad0[0x1670];
    s32 unk1670;
};

extern "C" s32 runtime__readWordAt0x1670(struct runtime__readWordAt0x1670Layout *object) {
    return object->unk1670;
}
