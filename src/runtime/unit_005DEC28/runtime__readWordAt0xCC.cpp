#include "types.h"
struct runtime__readWordAt0xCCLayout {
    char pad0[0xCC];
    s32 unkCC;
};

extern "C" s32 runtime__readWordAt0xCC(struct runtime__readWordAt0xCCLayout *object) {
    return object->unkCC;
}
