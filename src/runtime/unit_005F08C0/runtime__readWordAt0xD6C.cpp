#include "types.h"
struct runtime__readWordAt0xD6CLayout {
    char pad0[0xD6C];
    s32 unkD6C;
};

extern "C" s32 runtime__readWordAt0xD6C(struct runtime__readWordAt0xD6CLayout *object) {
    return object->unkD6C;
}
