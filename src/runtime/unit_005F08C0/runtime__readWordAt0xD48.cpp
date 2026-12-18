#include "types.h"
struct runtime__readWordAt0xD48Layout {
    char pad0[0xD48];
    s32 unkD48;
};

extern "C" s32 runtime__readWordAt0xD48(struct runtime__readWordAt0xD48Layout *object) {
    return object->unkD48;
}
