#include "types.h"

struct S { char pad[0x5C]; s32 unk5C; };

s32 ui__readWordAt0x5C_0025C300(S *arg0)
{
    return arg0->unk5C;
}
