#include "types.h"
struct runtime__readWordAt0x180_005F6318Layout {
    char pad0[0x180];
    s32 unk180;
};

extern "C" s32 runtime__readWordAt0x180_005F6318(struct runtime__readWordAt0x180_005F6318Layout *object) {
    return object->unk180;
}
