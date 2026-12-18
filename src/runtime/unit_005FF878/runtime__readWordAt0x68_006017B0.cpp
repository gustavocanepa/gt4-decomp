#include "types.h"
struct runtime__readWordAt0x68_006017B0Layout {
    char pad0[0x68];
    s32 unk68;
};

extern "C" s32 runtime__readWordAt0x68_006017B0(struct runtime__readWordAt0x68_006017B0Layout *object) {
    return object->unk68;
}
