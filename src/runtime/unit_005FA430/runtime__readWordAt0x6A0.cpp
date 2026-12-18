#include "types.h"
struct runtime__readWordAt0x6A0Layout {
    char pad0[0x6A0];
    s32 unk6A0;
};

extern "C" s32 runtime__readWordAt0x6A0(struct runtime__readWordAt0x6A0Layout *object) {
    return object->unk6A0;
}
