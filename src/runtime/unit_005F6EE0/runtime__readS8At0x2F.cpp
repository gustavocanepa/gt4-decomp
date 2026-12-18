#include "types.h"
struct runtime__readS8At0x2FLayout {
    char pad0[0x2F];
    s8 unk2F;
};

extern "C" s8 runtime__readS8At0x2F(struct runtime__readS8At0x2FLayout *object) {
    return object->unk2F;
}
