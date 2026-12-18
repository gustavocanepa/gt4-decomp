#include "types.h"
struct runtime__readWordAt0x2888Layout {
    char pad0[0x2888];
    s32 unk2888;
};

extern "C" s32 runtime__readWordAt0x2888(struct runtime__readWordAt0x2888Layout *object) {
    return object->unk2888;
}
