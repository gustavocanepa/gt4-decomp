#include "types.h"
struct runtime__readWordAt0xBC_005EA408Layout {
    char pad0[0xBC];
    s32 unkBC;
};

extern "C" s32 runtime__readWordAt0xBC_005EA408(struct runtime__readWordAt0xBC_005EA408Layout *object) {
    return object->unkBC;
}
