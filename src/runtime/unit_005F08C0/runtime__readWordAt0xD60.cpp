#include "types.h"
struct runtime__readWordAt0xD60Layout {
    char pad0[0xD60];
    s32 unkD60;
};

extern "C" s32 runtime__readWordAt0xD60(struct runtime__readWordAt0xD60Layout *object) {
    return object->unkD60;
}
