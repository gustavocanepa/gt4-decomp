#include "types.h"
struct runtime__readWordAt0x19CLayout {
    char pad0[0x19C];
    s32 unk19C;
};

extern "C" s32 runtime__readWordAt0x19C(struct runtime__readWordAt0x19CLayout *object) {
    return object->unk19C;
}
