#include "types.h"
struct runtime__readWordAt0xDC_005FB7B8Layout {
    char pad0[0xDC];
    s32 unkDC;
};

extern "C" s32 runtime__readWordAt0xDC_005FB7B8(struct runtime__readWordAt0xDC_005FB7B8Layout *object) {
    return object->unkDC;
}
