#include "types.h"
struct runtime__readWordAt0x6E0Layout {
    char pad0[0x6E0];
    s32 unk6E0;
};

extern "C" s32 runtime__readWordAt0x6E0(struct runtime__readWordAt0x6E0Layout *object) {
    return object->unk6E0;
}
