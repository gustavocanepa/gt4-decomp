#include "types.h"
struct runtime__readWordAt0x1C_00601628Layout {
    char pad0[0x1C];
    s32 unk1C;
};

extern "C" s32 runtime__readWordAt0x1C_00601628(struct runtime__readWordAt0x1C_00601628Layout *object) {
    return object->unk1C;
}
