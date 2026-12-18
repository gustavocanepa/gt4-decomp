#include "types.h"
struct runtime__readWordAt0xC_005E3728Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" s32 runtime__readWordAt0xC_005E3728(struct runtime__readWordAt0xC_005E3728Layout *object) {
    return object->unkC;
}
