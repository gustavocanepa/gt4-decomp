#include "types.h"
struct runtime__readWordAt0xA0_0060A810Layout {
    char pad0[0xA0];
    s32 unkA0;
};

extern "C" s32 runtime__readWordAt0xA0_0060A810(struct runtime__readWordAt0xA0_0060A810Layout *object) {
    return object->unkA0;
}
