#include "types.h"
struct runtime__readWordAt0xFDCLayout {
    char pad0[0xFDC];
    s32 unkFDC;
};

extern "C" s32 runtime__readWordAt0xFDC(struct runtime__readWordAt0xFDCLayout *object) {
    return object->unkFDC;
}
