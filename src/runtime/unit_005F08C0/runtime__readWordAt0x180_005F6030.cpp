#include "types.h"
struct runtime__readWordAt0x180_005F6030Layout {
    char pad0[0x180];
    s32 unk180;
};

extern "C" s32 runtime__readWordAt0x180_005F6030(struct runtime__readWordAt0x180_005F6030Layout *object) {
    return object->unk180;
}
