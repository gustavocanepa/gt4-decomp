#include "types.h"
struct runtime__readWordAt0x1100Layout {
    char pad0[0x1100];
    s32 unk1100;
};

extern "C" s32 runtime__readWordAt0x1100(struct runtime__readWordAt0x1100Layout *object) {
    return object->unk1100;
}
