#include "types.h"
struct runtime__readWordAt0x4CLayout {
    char pad0[0x4C];
    s32 unk4C;
};

extern "C" s32 runtime__readWordAt0x4C(struct runtime__readWordAt0x4CLayout *object) {
    return object->unk4C;
}
