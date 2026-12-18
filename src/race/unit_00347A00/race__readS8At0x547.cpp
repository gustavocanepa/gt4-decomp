#include "types.h"

struct S_003487F8 { char pad[0x547]; s8 unk547; };

extern "C" s8 race__readS8At0x547(S_003487F8 *object) {
    return object->unk547;
}
