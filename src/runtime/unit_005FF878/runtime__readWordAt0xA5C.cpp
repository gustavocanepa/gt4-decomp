#include "types.h"
struct runtime__readWordAt0xA5CLayout {
    char pad0[0xA5C];
    s32 unkA5C;
};

extern "C" s32 runtime__readWordAt0xA5C(struct runtime__readWordAt0xA5CLayout *object) {
    return object->unkA5C;
}
