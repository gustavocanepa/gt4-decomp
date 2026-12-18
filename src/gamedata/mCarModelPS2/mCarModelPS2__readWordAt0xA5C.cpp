#include "types.h"

struct S_00157598 { char pad[0xA5C]; s32 unkA5C; };

extern "C" s32 mCarModelPS2__readWordAt0xA5C(S_00157598 *object) {
    return object->unkA5C;
}
