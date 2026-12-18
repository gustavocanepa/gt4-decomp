#include "types.h"
struct runtime__readWordAt0x264Layout {
    char pad0[0x264];
    s32 unk264;
};

extern "C" s32 runtime__readWordAt0x264(struct runtime__readWordAt0x264Layout *object) {
    return object->unk264;
}
