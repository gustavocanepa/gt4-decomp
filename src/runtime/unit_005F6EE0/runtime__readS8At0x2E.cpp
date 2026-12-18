#include "types.h"
struct runtime__readS8At0x2ELayout {
    char pad0[0x2E];
    s8 unk2E;
};

extern "C" s8 runtime__readS8At0x2E(struct runtime__readS8At0x2ELayout *object) {
    return object->unk2E;
}
