#include "types.h"
struct runtime__readWordAt0xCCC_005F6868Layout {
    char pad0[0xCCC];
    s32 unkCCC;
};

extern "C" s32 runtime__readWordAt0xCCC_005F6868(struct runtime__readWordAt0xCCC_005F6868Layout *object) {
    return object->unkCCC;
}
