#include "types.h"
struct runtime__readWordAt0x58_005E8DC0Layout {
    char pad0[0x58];
    s32 unk58;
};

extern "C" s32 runtime__readWordAt0x58_005E8DC0(struct runtime__readWordAt0x58_005E8DC0Layout *object) {
    return object->unk58;
}
