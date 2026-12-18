#include "types.h"
struct runtime__readS8At0x2DLayout {
    char pad0[0x2D];
    s8 unk2D;
};

extern "C" s8 runtime__readS8At0x2D(struct runtime__readS8At0x2DLayout *object) {
    return object->unk2D;
}
