#include "types.h"
struct runtime__readWordAt0x100_005DA7E0Layout {
    char pad0[0x100];
    s32 unk100;
};

extern "C" s32 runtime__readWordAt0x100_005DA7E0(struct runtime__readWordAt0x100_005DA7E0Layout *object) {
    return object->unk100;
}
