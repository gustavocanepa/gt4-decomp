#include "types.h"
struct runtime__readWordAt0x10E0Layout {
    char pad0[0x10E0];
    s32 unk10E0;
};

extern "C" s32 runtime__readWordAt0x10E0(struct runtime__readWordAt0x10E0Layout *object) {
    return object->unk10E0;
}
