#include "types.h"
struct runtime__readWordAt0xE8_005FB7E0Layout {
    char pad0[0xE8];
    s32 unkE8;
};

extern "C" s32 runtime__readWordAt0xE8_005FB7E0(struct runtime__readWordAt0xE8_005FB7E0Layout *object) {
    return object->unkE8;
}
