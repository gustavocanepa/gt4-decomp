#include "types.h"
struct runtime__readS16At0x38Layout {
    char pad0[0x38];
    s16 unk38;
};

extern "C" s16 runtime__readS16At0x38(struct runtime__readS16At0x38Layout *object) {
    return object->unk38;
}
