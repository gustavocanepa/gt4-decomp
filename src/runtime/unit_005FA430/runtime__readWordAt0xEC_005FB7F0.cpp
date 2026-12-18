#include "types.h"
struct runtime__readWordAt0xEC_005FB7F0Layout {
    char pad0[0xEC];
    s32 unkEC;
};

extern "C" s32 runtime__readWordAt0xEC_005FB7F0(struct runtime__readWordAt0xEC_005FB7F0Layout *object) {
    return object->unkEC;
}
