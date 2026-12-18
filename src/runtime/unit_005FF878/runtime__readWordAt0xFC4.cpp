#include "types.h"
struct runtime__readWordAt0xFC4Layout {
    char pad0[0xFC4];
    s32 unkFC4;
};

extern "C" s32 runtime__readWordAt0xFC4(struct runtime__readWordAt0xFC4Layout *object) {
    return object->unkFC4;
}
