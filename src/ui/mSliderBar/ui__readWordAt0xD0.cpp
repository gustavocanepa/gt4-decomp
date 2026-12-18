#include "types.h"

struct S_002DF940 { char pad[0xD0]; s32 unkD0; };

extern "C" s32 ui__readWordAt0xD0(S_002DF940 *object) {
    return object->unkD0;
}
