#include "types.h"
struct runtime__readWordAt0xDC_005EA320Layout {
    char pad0[0xDC];
    s32 unkDC;
};

extern "C" s32 runtime__readWordAt0xDC_005EA320(struct runtime__readWordAt0xDC_005EA320Layout *object) {
    return object->unkDC;
}
