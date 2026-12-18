#include "types.h"
struct runtime__readWordAt0x10BCLayout {
    char pad0[0x10BC];
    s32 unk10BC;
};

extern "C" s32 runtime__readWordAt0x10BC(struct runtime__readWordAt0x10BCLayout *object) {
    return object->unk10BC;
}
