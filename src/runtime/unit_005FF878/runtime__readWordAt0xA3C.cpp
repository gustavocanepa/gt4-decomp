#include "types.h"
struct runtime__readWordAt0xA3CLayout {
    char pad0[0xA3C];
    s32 unkA3C;
};

extern "C" s32 runtime__readWordAt0xA3C(struct runtime__readWordAt0xA3CLayout *object) {
    return object->unkA3C;
}
