#include "types.h"
struct runtime__readWordAt0x17CLayout {
    char pad0[0x17C];
    s32 unk17C;
};

extern "C" s32 runtime__readWordAt0x17C(struct runtime__readWordAt0x17CLayout *object) {
    return object->unk17C;
}
