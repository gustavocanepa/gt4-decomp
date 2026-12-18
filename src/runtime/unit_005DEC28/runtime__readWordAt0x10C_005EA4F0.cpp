#include "types.h"
struct runtime__readWordAt0x10C_005EA4F0Layout {
    char pad0[0x10C];
    s32 unk10C;
};

extern "C" s32 runtime__readWordAt0x10C_005EA4F0(struct runtime__readWordAt0x10C_005EA4F0Layout *object) {
    return object->unk10C;
}
