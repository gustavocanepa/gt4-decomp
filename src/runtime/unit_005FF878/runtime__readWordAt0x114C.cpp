#include "types.h"
struct runtime__readWordAt0x114CLayout {
    char pad0[0x114C];
    s32 unk114C;
};

extern "C" s32 runtime__readWordAt0x114C(struct runtime__readWordAt0x114CLayout *object) {
    return object->unk114C;
}
