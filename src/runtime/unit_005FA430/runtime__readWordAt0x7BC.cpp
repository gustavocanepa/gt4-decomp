#include "types.h"
struct runtime__readWordAt0x7BCLayout {
    char pad0[0x7BC];
    s32 unk7BC;
};

extern "C" s32 runtime__readWordAt0x7BC(struct runtime__readWordAt0x7BCLayout *object) {
    return object->unk7BC;
}
