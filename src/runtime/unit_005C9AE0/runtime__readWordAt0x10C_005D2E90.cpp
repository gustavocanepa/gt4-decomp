#include "types.h"
struct runtime__readWordAt0x10C_005D2E90Layout {
    char pad0[0x10C];
    s32 unk10C;
};

extern "C" s32 runtime__readWordAt0x10C_005D2E90(struct runtime__readWordAt0x10C_005D2E90Layout *object) {
    return object->unk10C;
}
