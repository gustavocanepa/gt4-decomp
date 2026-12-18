#include "types.h"
struct runtime__readWordAt0xD0Layout {
    char pad0[0xD0];
    s32 unkD0;
};

extern "C" s32 runtime__readWordAt0xD0(struct runtime__readWordAt0xD0Layout *object) {
    return object->unkD0;
}
