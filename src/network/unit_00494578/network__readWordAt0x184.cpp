#include "types.h"
struct network__readWordAt0x184Layout {
    char pad0[0x184];
    s32 unk184;
};

extern "C" s32 network__readWordAt0x184(struct network__readWordAt0x184Layout *object) {
    return object->unk184;
}
