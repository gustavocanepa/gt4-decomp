#include "types.h"
struct runtime__readWordAt0x345CLayout {
    char pad0[0x345C];
    s32 unk345C;
};

extern "C" s32 runtime__readWordAt0x345C(struct runtime__readWordAt0x345CLayout *object) {
    return object->unk345C;
}
