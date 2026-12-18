#include "types.h"
struct runtime__readWordAt0x1174Layout {
    char pad0[0x1174];
    s32 unk1174;
};

extern "C" s32 runtime__readWordAt0x1174(struct runtime__readWordAt0x1174Layout *object) {
    return object->unk1174;
}
