#include "types.h"
struct runtime__readWordAt0x64_00608F80Layout {
    char pad0[0x64];
    s32 unk64;
};

extern "C" s32 runtime__readWordAt0x64_00608F80(struct runtime__readWordAt0x64_00608F80Layout *object) {
    return object->unk64;
}
