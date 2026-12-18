#include "types.h"
struct runtime__readWordAt0x18_00605168Layout {
    char pad0[0x18];
    s32 unk18;
};

extern "C" s32 runtime__readWordAt0x18_00605168(struct runtime__readWordAt0x18_00605168Layout *object) {
    return object->unk18;
}
