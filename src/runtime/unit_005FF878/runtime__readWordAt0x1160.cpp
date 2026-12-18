#include "types.h"
struct runtime__readWordAt0x1160Layout {
    char pad0[0x1160];
    s32 unk1160;
};

extern "C" s32 runtime__readWordAt0x1160(struct runtime__readWordAt0x1160Layout *object) {
    return object->unk1160;
}
