#include "types.h"
struct engine__readWordAt0x10CLayout {
    char pad0[0x10C];
    s32 unk10C;
};

extern "C" s32 engine__readWordAt0x10C(struct engine__readWordAt0x10CLayout *object) {
    return object->unk10C;
}
