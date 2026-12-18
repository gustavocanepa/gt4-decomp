#include "types.h"
struct runtime__readWordAt0x7C_005C3470Layout {
    char pad0[0x7C];
    s32 unk7C;
};

extern "C" s32 runtime__readWordAt0x7C_005C3470(struct runtime__readWordAt0x7C_005C3470Layout *object) {
    return object->unk7C;
}
