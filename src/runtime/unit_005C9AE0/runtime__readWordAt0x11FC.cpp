#include "types.h"
struct runtime__readWordAt0x11FCLayout {
    char pad0[0x11FC];
    s32 unk11FC;
};

extern "C" s32 runtime__readWordAt0x11FC(struct runtime__readWordAt0x11FCLayout *object) {
    return object->unk11FC;
}
