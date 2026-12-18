#include "types.h"
struct runtime__readWordAt0x1114Layout {
    char pad0[0x1114];
    s32 unk1114;
};

extern "C" s32 runtime__readWordAt0x1114(struct runtime__readWordAt0x1114Layout *object) {
    return object->unk1114;
}
