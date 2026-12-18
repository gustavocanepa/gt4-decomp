#include "types.h"
struct runtime__readWordAt0x110CLayout {
    char pad0[0x110C];
    s32 unk110C;
};

extern "C" s32 runtime__readWordAt0x110C(struct runtime__readWordAt0x110CLayout *object) {
    return object->unk110C;
}
