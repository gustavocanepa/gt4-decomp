#include "types.h"
struct runtime__readWordAt0x11DCLayout {
    char pad0[0x11DC];
    s32 unk11DC;
};

extern "C" s32 runtime__readWordAt0x11DC(struct runtime__readWordAt0x11DCLayout *object) {
    return object->unk11DC;
}
