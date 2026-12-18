#include "types.h"

struct S { char pad[0x10]; s32 unk10; };

extern "C" s32 ui__readWordAt0x10_00215B80(S *object) {
    return object->unk10;
}
