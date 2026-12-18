#include "types.h"
struct runtime__readWordAt0x2E0Layout {
    char pad0[0x2E0];
    s32 unk2E0;
};

extern "C" s32 runtime__readWordAt0x2E0(struct runtime__readWordAt0x2E0Layout *object) {
    return object->unk2E0;
}
