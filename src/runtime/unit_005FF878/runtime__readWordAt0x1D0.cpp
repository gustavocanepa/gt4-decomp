#include "types.h"
struct runtime__readWordAt0x1D0Layout {
    char pad0[0x1D0];
    s32 unk1D0;
};

extern "C" s32 runtime__readWordAt0x1D0(struct runtime__readWordAt0x1D0Layout *object) {
    return object->unk1D0;
}
