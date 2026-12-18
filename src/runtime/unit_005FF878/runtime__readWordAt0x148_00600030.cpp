#include "types.h"
struct runtime__readWordAt0x148_00600030Layout {
    char pad0[0x148];
    s32 unk148;
};

extern "C" s32 runtime__readWordAt0x148_00600030(struct runtime__readWordAt0x148_00600030Layout *object) {
    return object->unk148;
}
