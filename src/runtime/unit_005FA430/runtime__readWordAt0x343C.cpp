#include "types.h"
struct runtime__readWordAt0x343CLayout {
    char pad0[0x343C];
    s32 unk343C;
};

extern "C" s32 runtime__readWordAt0x343C(struct runtime__readWordAt0x343CLayout *object) {
    return object->unk343C;
}
