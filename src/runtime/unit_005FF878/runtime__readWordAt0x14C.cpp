#include "types.h"
struct runtime__readWordAt0x14CLayout {
    char pad0[0x14C];
    s32 unk14C;
};

extern "C" s32 runtime__readWordAt0x14C(struct runtime__readWordAt0x14CLayout *object) {
    return object->unk14C;
}
