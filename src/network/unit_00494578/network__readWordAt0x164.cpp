#include "types.h"
struct network__readWordAt0x164Layout {
    char pad0[0x164];
    s32 unk164;
};

extern "C" s32 network__readWordAt0x164(struct network__readWordAt0x164Layout *object) {
    return object->unk164;
}
