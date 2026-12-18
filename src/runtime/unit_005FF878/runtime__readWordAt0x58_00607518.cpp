#include "types.h"
struct runtime__readWordAt0x58_00607518Layout {
    char pad0[0x58];
    s32 unk58;
};

extern "C" s32 runtime__readWordAt0x58_00607518(struct runtime__readWordAt0x58_00607518Layout *object) {
    return object->unk58;
}
