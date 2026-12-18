/* GCC runtime (gcc 2000-10-03 snapshot, libgcc.a): a function of libgcc.a (libgcc2.c, config/fp-bit.c or frame.c), in libgcc.a's code at 0x5ba060-0x5c1ce0.
 * licence: gcc-runtime (GPL with the GCC runtime exception, see THIRD_PARTY.md) */
#include "types.h"
struct runtime__readS16At0x6_005BCEF0Layout {
    char pad0[0x6];
    s16 unk6;
};

extern "C" s16 runtime__readS16At0x6_005BCEF0(struct runtime__readS16At0x6_005BCEF0Layout *object) {
    return object->unk6;
}
