#include "types.h"
struct race__readWordAt0x150Layout {
    char pad0[0x150];
    s32 unk150;
};

extern "C" s32 race__readWordAt0x150(struct race__readWordAt0x150Layout *object) {
    return object->unk150;
}
