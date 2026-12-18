#include "types.h"
struct runtime__readWordAt0xBC_005E6448Layout {
    char pad0[0xBC];
    s32 unkBC;
};

extern "C" s32 runtime__readWordAt0xBC_005E6448(struct runtime__readWordAt0xBC_005E6448Layout *object) {
    return object->unkBC;
}
