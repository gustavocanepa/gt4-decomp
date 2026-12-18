#include "types.h"
struct runtime__readWordAt0xEC_005DBA38Layout {
    char pad0[0xEC];
    s32 unkEC;
};

extern "C" s32 runtime__readWordAt0xEC_005DBA38(struct runtime__readWordAt0xEC_005DBA38Layout *object) {
    return object->unkEC;
}
