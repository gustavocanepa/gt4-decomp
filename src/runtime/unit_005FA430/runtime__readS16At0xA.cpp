#include "types.h"
struct runtime__readS16At0xALayout {
    char pad0[0xA];
    s16 unkA;
};

extern "C" s16 runtime__readS16At0xA(struct runtime__readS16At0xALayout *object) {
    return object->unkA;
}
