#include "types.h"
struct runtime__readS16At0x3ALayout {
    char pad0[0x3A];
    s16 unk3A;
};

extern "C" s16 runtime__readS16At0x3A(struct runtime__readS16At0x3ALayout *object) {
    return object->unk3A;
}
