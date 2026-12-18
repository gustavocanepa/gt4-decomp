#include "types.h"
struct runtime__readWordAt0x180_005F5EA8Layout {
    char pad0[0x180];
    s32 unk180;
};

extern "C" s32 runtime__readWordAt0x180_005F5EA8(struct runtime__readWordAt0x180_005F5EA8Layout *object) {
    return object->unk180;
}
