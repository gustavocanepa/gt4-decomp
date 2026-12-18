#include "types.h"
struct runtime__readWordAt0x1A0Layout {
    char pad0[0x1A0];
    s32 unk1A0;
};

extern "C" s32 runtime__readWordAt0x1A0(struct runtime__readWordAt0x1A0Layout *object) {
    return object->unk1A0;
}
