#include "types.h"
struct runtime__readWordAt0xCDCLayout {
    char pad0[0xCDC];
    s32 unkCDC;
};

extern "C" s32 runtime__readWordAt0xCDC(struct runtime__readWordAt0xCDCLayout *object) {
    return object->unkCDC;
}
