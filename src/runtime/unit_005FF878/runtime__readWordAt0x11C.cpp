#include "types.h"
struct runtime__readWordAt0x11CLayout {
    char pad0[0x11C];
    s32 unk11C;
};

extern "C" s32 runtime__readWordAt0x11C(struct runtime__readWordAt0x11CLayout *object) {
    return object->unk11C;
}
