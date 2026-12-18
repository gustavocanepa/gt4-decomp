#include "types.h"
struct runtime__readWordAt0x40CLayout {
    char pad0[0x40C];
    s32 unk40C;
};

extern "C" s32 runtime__readWordAt0x40C(struct runtime__readWordAt0x40CLayout *object) {
    return object->unk40C;
}
