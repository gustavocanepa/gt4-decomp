#include "types.h"
struct runtime__readWordAt0x115CLayout {
    char pad0[0x115C];
    s32 unk115C;
};

extern "C" s32 runtime__readWordAt0x115C(struct runtime__readWordAt0x115CLayout *object) {
    return object->unk115C;
}
