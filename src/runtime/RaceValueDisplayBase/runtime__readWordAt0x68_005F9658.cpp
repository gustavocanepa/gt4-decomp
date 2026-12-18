#include "types.h"
struct runtime__readWordAt0x68_005F9658Layout {
    char pad0[0x68];
    s32 unk68;
};

extern "C" s32 runtime__readWordAt0x68_005F9658(struct runtime__readWordAt0x68_005F9658Layout *object) {
    return object->unk68;
}
