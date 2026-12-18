#include "types.h"
struct race__readWordAt0x180Layout {
    char pad0[0x180];
    s32 unk180;
};

extern "C" s32 race__readWordAt0x180(struct race__readWordAt0x180Layout *object) {
    return object->unk180;
}
