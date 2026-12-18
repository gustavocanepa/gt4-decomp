#include "types.h"
struct runtime__readWordAt0xCC0_0060F058Layout {
    char pad0[0xCC0];
    s32 unkCC0;
};

extern "C" s32 runtime__readWordAt0xCC0_0060F058(struct runtime__readWordAt0xCC0_0060F058Layout *object) {
    return object->unkCC0;
}
