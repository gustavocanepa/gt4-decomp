#include "types.h"
struct runtime__readS16At0x44Layout {
    char pad0[0x44];
    s16 unk44;
};

extern "C" s16 runtime__readS16At0x44(struct runtime__readS16At0x44Layout *object) {
    return object->unk44;
}
