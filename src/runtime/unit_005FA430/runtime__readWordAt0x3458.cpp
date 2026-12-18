#include "types.h"
struct runtime__readWordAt0x3458Layout {
    char pad0[0x3458];
    s32 unk3458;
};

extern "C" s32 runtime__readWordAt0x3458(struct runtime__readWordAt0x3458Layout *object) {
    return object->unk3458;
}
