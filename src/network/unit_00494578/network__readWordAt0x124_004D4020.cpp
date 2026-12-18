#include "types.h"
struct network__readWordAt0x124_004D4020Layout {
    char pad0[0x124];
    s32 unk124;
};

extern "C" s32 network__readWordAt0x124_004D4020(struct network__readWordAt0x124_004D4020Layout *object) {
    return object->unk124;
}
