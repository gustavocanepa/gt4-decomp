#include "types.h"
struct runtime__readWordAt0xD54Layout {
    char pad0[0xD54];
    s32 unkD54;
};

extern "C" s32 runtime__readWordAt0xD54(struct runtime__readWordAt0xD54Layout *object) {
    return object->unkD54;
}
