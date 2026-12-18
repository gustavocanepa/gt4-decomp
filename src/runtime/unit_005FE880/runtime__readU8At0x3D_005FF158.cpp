#include "types.h"
struct runtime__readU8At0x3D_005FF158Layout {
    char pad0[0x3D];
    u8 unk3D;
};

extern "C" u8 runtime__readU8At0x3D_005FF158(struct runtime__readU8At0x3D_005FF158Layout *object) {
    return object->unk3D;
}
