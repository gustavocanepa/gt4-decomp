#include "types.h"
struct network__readWordAt0x16CLayout {
    char pad0[0x16C];
    s32 unk16C;
};

extern "C" s32 network__readWordAt0x16C(struct network__readWordAt0x16CLayout *object) {
    return object->unk16C;
}
