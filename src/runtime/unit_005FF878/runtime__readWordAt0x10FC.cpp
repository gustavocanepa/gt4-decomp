#include "types.h"
struct runtime__readWordAt0x10FCLayout {
    char pad0[0x10FC];
    s32 unk10FC;
};

extern "C" s32 runtime__readWordAt0x10FC(struct runtime__readWordAt0x10FCLayout *object) {
    return object->unk10FC;
}
