#include "types.h"
struct runtime__readWordAt0xD5CLayout {
    char pad0[0xD5C];
    s32 unkD5C;
};

extern "C" s32 runtime__readWordAt0xD5C(struct runtime__readWordAt0xD5CLayout *object) {
    return object->unkD5C;
}
