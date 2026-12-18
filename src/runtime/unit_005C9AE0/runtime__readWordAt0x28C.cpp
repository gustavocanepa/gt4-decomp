#include "types.h"
struct runtime__readWordAt0x28CLayout {
    char pad0[0x28C];
    s32 unk28C;
};

extern "C" s32 runtime__readWordAt0x28C(struct runtime__readWordAt0x28CLayout *object) {
    return object->unk28C;
}
