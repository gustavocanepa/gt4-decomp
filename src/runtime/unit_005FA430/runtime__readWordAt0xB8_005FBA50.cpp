#include "types.h"
struct runtime__readWordAt0xB8_005FBA50Layout {
    char pad0[0xB8];
    s32 unkB8;
};

extern "C" s32 runtime__readWordAt0xB8_005FBA50(struct runtime__readWordAt0xB8_005FBA50Layout *object) {
    return object->unkB8;
}
