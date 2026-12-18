#include "types.h"
struct runtime__readWordAt0xACCLayout {
    char pad0[0xACC];
    s32 unkACC;
};

extern "C" s32 runtime__readWordAt0xACC(struct runtime__readWordAt0xACCLayout *object) {
    return object->unkACC;
}
