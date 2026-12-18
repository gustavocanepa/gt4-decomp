#include "types.h"
struct runtime__readWordAt0xD28Layout {
    char pad0[0xD28];
    s32 unkD28;
};

extern "C" s32 runtime__readWordAt0xD28(struct runtime__readWordAt0xD28Layout *object) {
    return object->unkD28;
}
