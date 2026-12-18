#include "types.h"
struct runtime__readWordAt0x9BCLayout {
    char pad0[0x9BC];
    s32 unk9BC;
};

extern "C" s32 runtime__readWordAt0x9BC(struct runtime__readWordAt0x9BCLayout *object) {
    return object->unk9BC;
}
