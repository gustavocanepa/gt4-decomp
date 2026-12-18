#include "types.h"
struct runtime__readU8At0x4FLayout {
    char pad0[0x4F];
    u8 unk4F;
};

extern "C" u8 runtime__readU8At0x4F(struct runtime__readU8At0x4FLayout *object) {
    return object->unk4F;
}
