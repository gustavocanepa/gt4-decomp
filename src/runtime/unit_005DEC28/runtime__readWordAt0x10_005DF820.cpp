#include "types.h"
struct runtime__readWordAt0x10_005DF820Layout {
    char pad0[0x10];
    s32 unk10;
};

extern "C" s32 runtime__readWordAt0x10_005DF820(struct runtime__readWordAt0x10_005DF820Layout *object) {
    return object->unk10;
}
