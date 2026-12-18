#include "types.h"
struct runtime__readWordAt0xCCC_0060F050Layout {
    char pad0[0xCCC];
    s32 unkCCC;
};

extern "C" s32 runtime__readWordAt0xCCC_0060F050(struct runtime__readWordAt0xCCC_0060F050Layout *object) {
    return object->unkCCC;
}
