#include "types.h"

struct S { char pad[0x434]; s32 unk434; };

extern "C" s32 engine__readWordAt0x434(S *object) {
    return object->unk434;
}
