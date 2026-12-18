#include "types.h"
struct runtime__readWordAt0xD1CLayout {
    char pad0[0xD1C];
    s32 unkD1C;
};

extern "C" s32 runtime__readWordAt0xD1C(struct runtime__readWordAt0xD1CLayout *object) {
    return object->unkD1C;
}
