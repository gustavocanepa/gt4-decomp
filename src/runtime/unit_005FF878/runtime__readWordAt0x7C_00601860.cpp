#include "types.h"
struct runtime__readWordAt0x7C_00601860Layout {
    char pad0[0x7C];
    s32 unk7C;
};

extern "C" s32 runtime__readWordAt0x7C_00601860(struct runtime__readWordAt0x7C_00601860Layout *object) {
    return object->unk7C;
}
