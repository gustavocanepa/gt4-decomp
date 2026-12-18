#include "types.h"
struct runtime__readWordAt0x180_005C99B0Layout {
    char pad0[0x180];
    s32 unk180;
};

extern "C" s32 runtime__readWordAt0x180_005C99B0(struct runtime__readWordAt0x180_005C99B0Layout *object) {
    return object->unk180;
}
