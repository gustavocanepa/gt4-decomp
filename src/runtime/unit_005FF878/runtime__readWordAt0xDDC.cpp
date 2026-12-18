#include "types.h"
struct runtime__readWordAt0xDDCLayout {
    char pad0[0xDDC];
    s32 unkDDC;
};

extern "C" s32 runtime__readWordAt0xDDC(struct runtime__readWordAt0xDDCLayout *object) {
    return object->unkDDC;
}
