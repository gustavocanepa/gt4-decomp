#include "types.h"
struct runtime__readWordAt0xBC_005F51D0Layout {
    char pad0[0xBC];
    s32 unkBC;
};

extern "C" s32 runtime__readWordAt0xBC_005F51D0(struct runtime__readWordAt0xBC_005F51D0Layout *object) {
    return object->unkBC;
}
