#include "types.h"
struct runtime__readWordAt0x112CLayout {
    char pad0[0x112C];
    s32 unk112C;
};

extern "C" s32 runtime__readWordAt0x112C(struct runtime__readWordAt0x112CLayout *object) {
    return object->unk112C;
}
