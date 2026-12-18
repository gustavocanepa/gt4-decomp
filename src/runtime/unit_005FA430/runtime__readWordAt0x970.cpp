#include "types.h"
struct runtime__readWordAt0x970Layout {
    char pad0[0x970];
    s32 unk970;
};

extern "C" s32 runtime__readWordAt0x970(struct runtime__readWordAt0x970Layout *object) {
    return object->unk970;
}
