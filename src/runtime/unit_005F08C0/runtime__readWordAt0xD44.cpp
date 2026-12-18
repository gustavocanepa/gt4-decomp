#include "types.h"
struct runtime__readWordAt0xD44Layout {
    char pad0[0xD44];
    s32 unkD44;
};

extern "C" s32 runtime__readWordAt0xD44(struct runtime__readWordAt0xD44Layout *object) {
    return object->unkD44;
}
