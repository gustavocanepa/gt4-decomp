#include "types.h"
struct runtime__readWordAt0xE0_005EA330Layout {
    char pad0[0xE0];
    s32 unkE0;
};

extern "C" s32 runtime__readWordAt0xE0_005EA330(struct runtime__readWordAt0xE0_005EA330Layout *object) {
    return object->unkE0;
}
