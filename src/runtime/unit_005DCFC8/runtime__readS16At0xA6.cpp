#include "types.h"
struct runtime__readS16At0xA6Layout {
    char pad0[0xA6];
    s16 unkA6;
};

extern "C" s16 runtime__readS16At0xA6(struct runtime__readS16At0xA6Layout *object) {
    return object->unkA6;
}
