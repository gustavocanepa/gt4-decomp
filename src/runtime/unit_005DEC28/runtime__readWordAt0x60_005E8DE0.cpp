#include "types.h"
struct runtime__readWordAt0x60_005E8DE0Layout {
    char pad0[0x60];
    s32 unk60;
};

extern "C" s32 runtime__readWordAt0x60_005E8DE0(struct runtime__readWordAt0x60_005E8DE0Layout *object) {
    return object->unk60;
}
