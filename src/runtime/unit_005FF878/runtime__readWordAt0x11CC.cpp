#include "types.h"
struct runtime__readWordAt0x11CCLayout {
    char pad0[0x11CC];
    s32 unk11CC;
};

extern "C" s32 runtime__readWordAt0x11CC(struct runtime__readWordAt0x11CCLayout *object) {
    return object->unk11CC;
}
