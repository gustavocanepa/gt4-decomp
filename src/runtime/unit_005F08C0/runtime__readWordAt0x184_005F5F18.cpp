#include "types.h"
struct runtime__readWordAt0x184_005F5F18Layout {
    char pad0[0x184];
    s32 unk184;
};

extern "C" s32 runtime__readWordAt0x184_005F5F18(struct runtime__readWordAt0x184_005F5F18Layout *object) {
    return object->unk184;
}
