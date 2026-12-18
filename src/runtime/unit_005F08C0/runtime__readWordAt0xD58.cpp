#include "types.h"
struct runtime__readWordAt0xD58Layout {
    char pad0[0xD58];
    s32 unkD58;
};

extern "C" s32 runtime__readWordAt0xD58(struct runtime__readWordAt0xD58Layout *object) {
    return object->unkD58;
}
