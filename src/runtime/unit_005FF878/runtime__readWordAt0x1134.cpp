#include "types.h"
struct runtime__readWordAt0x1134Layout {
    char pad0[0x1134];
    s32 unk1134;
};

extern "C" s32 runtime__readWordAt0x1134(struct runtime__readWordAt0x1134Layout *object) {
    return object->unk1134;
}
