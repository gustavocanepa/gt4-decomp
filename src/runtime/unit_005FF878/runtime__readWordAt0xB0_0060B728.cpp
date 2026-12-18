#include "types.h"
struct runtime__readWordAt0xB0_0060B728Layout {
    char pad0[0xB0];
    s32 unkB0;
};

extern "C" s32 runtime__readWordAt0xB0_0060B728(struct runtime__readWordAt0xB0_0060B728Layout *object) {
    return object->unkB0;
}
