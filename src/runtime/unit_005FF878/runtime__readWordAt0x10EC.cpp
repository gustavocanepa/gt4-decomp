#include "types.h"
struct runtime__readWordAt0x10ECLayout {
    char pad0[0x10EC];
    s32 unk10EC;
};

extern "C" s32 runtime__readWordAt0x10EC(struct runtime__readWordAt0x10ECLayout *object) {
    return object->unk10EC;
}
