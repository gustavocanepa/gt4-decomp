#include "types.h"

struct S_0025C2E0 { char pad[0x58]; s32 unk58; };

extern "C" s32 ui__readWordAt0x58_0025C2E0(S_0025C2E0 *object) {
    return object->unk58;
}
