#include "types.h"
struct runtime__readWordAt0x1E0Layout {
    char pad0[0x1E0];
    s32 unk1E0;
};

extern "C" s32 runtime__readWordAt0x1E0(struct runtime__readWordAt0x1E0Layout *object) {
    return object->unk1E0;
}
