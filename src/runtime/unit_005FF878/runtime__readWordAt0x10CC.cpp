#include "types.h"
struct runtime__readWordAt0x10CCLayout {
    char pad0[0x10CC];
    s32 unk10CC;
};

extern "C" s32 runtime__readWordAt0x10CC(struct runtime__readWordAt0x10CCLayout *object) {
    return object->unk10CC;
}
