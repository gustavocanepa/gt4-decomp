#include "types.h"
struct runtime__readWordAt0xEC_005DBA30Layout {
    char pad0[0xEC];
    s32 unkEC;
};

extern "C" s32 runtime__readWordAt0xEC_005DBA30(struct runtime__readWordAt0xEC_005DBA30Layout *object) {
    return object->unkEC;
}
