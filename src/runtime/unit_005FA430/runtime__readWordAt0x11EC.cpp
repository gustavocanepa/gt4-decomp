#include "types.h"
struct runtime__readWordAt0x11ECLayout {
    char pad0[0x11EC];
    s32 unk11EC;
};

extern "C" s32 runtime__readWordAt0x11EC(struct runtime__readWordAt0x11ECLayout *object) {
    return object->unk11EC;
}
