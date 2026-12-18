#include "types.h"
struct runtime__readWordAt0x1120Layout {
    char pad0[0x1120];
    s32 unk1120;
};

extern "C" s32 runtime__readWordAt0x1120(struct runtime__readWordAt0x1120Layout *object) {
    return object->unk1120;
}
