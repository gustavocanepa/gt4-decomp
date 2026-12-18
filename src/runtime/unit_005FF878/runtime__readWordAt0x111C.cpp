#include "types.h"
struct runtime__readWordAt0x111CLayout {
    char pad0[0x111C];
    s32 unk111C;
};

extern "C" s32 runtime__readWordAt0x111C(struct runtime__readWordAt0x111CLayout *object) {
    return object->unk111C;
}
