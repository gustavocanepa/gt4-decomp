#include "types.h"
struct runtime__readWordAt0xD2CLayout {
    char pad0[0xD2C];
    s32 unkD2C;
};

extern "C" s32 runtime__readWordAt0xD2C(struct runtime__readWordAt0xD2CLayout *object) {
    return object->unkD2C;
}
