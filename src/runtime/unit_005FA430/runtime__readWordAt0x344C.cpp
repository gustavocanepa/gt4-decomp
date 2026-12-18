#include "types.h"
struct runtime__readWordAt0x344CLayout {
    char pad0[0x344C];
    s32 unk344C;
};

extern "C" s32 runtime__readWordAt0x344C(struct runtime__readWordAt0x344CLayout *object) {
    return object->unk344C;
}
