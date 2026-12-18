#include "types.h"
struct runtime__readWordAt0x1158Layout {
    char pad0[0x1158];
    s32 unk1158;
};

extern "C" s32 runtime__readWordAt0x1158(struct runtime__readWordAt0x1158Layout *object) {
    return object->unk1158;
}
