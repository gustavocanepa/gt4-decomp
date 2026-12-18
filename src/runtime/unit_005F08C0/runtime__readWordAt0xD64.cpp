#include "types.h"
struct runtime__readWordAt0xD64Layout {
    char pad0[0xD64];
    s32 unkD64;
};

extern "C" s32 runtime__readWordAt0xD64(struct runtime__readWordAt0xD64Layout *object) {
    return object->unkD64;
}
