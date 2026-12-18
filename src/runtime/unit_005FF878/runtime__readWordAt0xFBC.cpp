#include "types.h"
struct runtime__readWordAt0xFBCLayout {
    char pad0[0xFBC];
    s32 unkFBC;
};

extern "C" s32 runtime__readWordAt0xFBC(struct runtime__readWordAt0xFBCLayout *object) {
    return object->unkFBC;
}
