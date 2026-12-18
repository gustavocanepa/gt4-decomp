#include "types.h"
struct runtime__readWordAt0x29CLayout {
    char pad0[0x29C];
    s32 unk29C;
};

extern "C" s32 runtime__readWordAt0x29C(struct runtime__readWordAt0x29CLayout *object) {
    return object->unk29C;
}
