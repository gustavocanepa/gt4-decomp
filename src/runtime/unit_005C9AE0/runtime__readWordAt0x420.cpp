#include "types.h"
struct runtime__readWordAt0x420Layout {
    char pad0[0x420];
    s32 unk420;
};

extern "C" s32 runtime__readWordAt0x420(struct runtime__readWordAt0x420Layout *object) {
    return object->unk420;
}
