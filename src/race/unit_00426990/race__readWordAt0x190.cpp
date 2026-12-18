#include "types.h"
struct race__readWordAt0x190Layout {
    char pad0[0x190];
    s32 unk190;
};

extern "C" s32 race__readWordAt0x190(struct race__readWordAt0x190Layout *object) {
    return object->unk190;
}
