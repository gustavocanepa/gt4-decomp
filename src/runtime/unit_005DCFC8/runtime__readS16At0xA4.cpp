#include "types.h"
struct runtime__readS16At0xA4Layout {
    char pad0[0xA4];
    s16 unkA4;
};

extern "C" s16 runtime__readS16At0xA4(struct runtime__readS16At0xA4Layout *object) {
    return object->unkA4;
}
