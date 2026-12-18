#include "types.h"
struct runtime__readWordAt0xD80Layout {
    char pad0[0xD80];
    s32 unkD80;
};

extern "C" s32 runtime__readWordAt0xD80(struct runtime__readWordAt0xD80Layout *object) {
    return object->unkD80;
}
