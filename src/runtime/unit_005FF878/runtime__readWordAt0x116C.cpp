#include "types.h"
struct runtime__readWordAt0x116CLayout {
    char pad0[0x116C];
    s32 unk116C;
};

extern "C" s32 runtime__readWordAt0x116C(struct runtime__readWordAt0x116CLayout *object) {
    return object->unk116C;
}
