#include "types.h"
struct runtime__readWordAt0xF0_005CDE40Layout {
    char pad0[0xF0];
    s32 unkF0;
};

extern "C" s32 runtime__readWordAt0xF0_005CDE40(struct runtime__readWordAt0xF0_005CDE40Layout *object) {
    return object->unkF0;
}
