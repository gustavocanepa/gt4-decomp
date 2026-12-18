#include "types.h"
struct runtime__readS16At0xCLayout {
    char pad0[0xC];
    s16 unkC;
};

extern "C" s16 runtime__readS16At0xC(struct runtime__readS16At0xCLayout *object) {
    return object->unkC;
}
