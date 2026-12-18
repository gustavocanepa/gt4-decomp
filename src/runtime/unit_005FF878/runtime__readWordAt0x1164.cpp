#include "types.h"
struct runtime__readWordAt0x1164Layout {
    char pad0[0x1164];
    s32 unk1164;
};

extern "C" s32 runtime__readWordAt0x1164(struct runtime__readWordAt0x1164Layout *object) {
    return object->unk1164;
}
