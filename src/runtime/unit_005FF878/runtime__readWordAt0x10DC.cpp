#include "types.h"
struct runtime__readWordAt0x10DCLayout {
    char pad0[0x10DC];
    s32 unk10DC;
};

extern "C" s32 runtime__readWordAt0x10DC(struct runtime__readWordAt0x10DCLayout *object) {
    return object->unk10DC;
}
