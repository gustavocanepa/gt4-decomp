#include "types.h"
struct runtime__readWordAt0x68_005F9728Layout {
    char pad0[0x68];
    s32 unk68;
};

extern "C" s32 runtime__readWordAt0x68_005F9728(struct runtime__readWordAt0x68_005F9728Layout *object) {
    return object->unk68;
}
