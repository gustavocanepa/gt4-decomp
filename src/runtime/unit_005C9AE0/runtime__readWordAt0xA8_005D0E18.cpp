#include "types.h"
struct runtime__readWordAt0xA8_005D0E18Layout {
    char pad0[0xA8];
    s32 unkA8;
};

extern "C" s32 runtime__readWordAt0xA8_005D0E18(struct runtime__readWordAt0xA8_005D0E18Layout *object) {
    return object->unkA8;
}
