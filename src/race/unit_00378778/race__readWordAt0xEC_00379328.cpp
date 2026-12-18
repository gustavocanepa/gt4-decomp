#include "types.h"
struct race__readWordAt0xEC_00379328Layout {
    char pad0[0xEC];
    s32 unkEC;
};

extern "C" s32 race__readWordAt0xEC_00379328(struct race__readWordAt0xEC_00379328Layout *object) {
    return object->unkEC;
}
