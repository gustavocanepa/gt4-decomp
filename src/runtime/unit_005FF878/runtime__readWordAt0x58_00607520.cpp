#include "types.h"
struct runtime__readWordAt0x58_00607520Layout {
    char pad0[0x58];
    s32 unk58;
};

extern "C" s32 runtime__readWordAt0x58_00607520(struct runtime__readWordAt0x58_00607520Layout *object) {
    return object->unk58;
}
