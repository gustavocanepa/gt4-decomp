#include "types.h"
struct runtime__readWordAt0x117CLayout {
    char pad0[0x117C];
    s32 unk117C;
};

extern "C" s32 runtime__readWordAt0x117C(struct runtime__readWordAt0x117CLayout *object) {
    return object->unk117C;
}
