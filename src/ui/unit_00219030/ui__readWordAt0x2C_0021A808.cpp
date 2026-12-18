#include "types.h"

struct S_0021A808 { char pad[0x2C]; s32 unk2C; };

extern "C" s32 ui__readWordAt0x2C_0021A808(S_0021A808 *object) {
    return object->unk2C;
}
