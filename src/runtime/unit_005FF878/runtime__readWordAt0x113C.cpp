#include "types.h"
struct runtime__readWordAt0x113CLayout {
    char pad0[0x113C];
    s32 unk113C;
};

extern "C" s32 runtime__readWordAt0x113C(struct runtime__readWordAt0x113CLayout *object) {
    return object->unk113C;
}
