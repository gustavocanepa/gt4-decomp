/* GCC runtime (gcc 2000-10-03 snapshot, libgcc.a): a function of libgcc.a (libgcc2.c, config/fp-bit.c or frame.c), in libgcc.a's code at 0x5ba060-0x5c1ce0.
 * licence: gcc-runtime (GPL with the GCC runtime exception, see THIRD_PARTY.md) */
#include "types.h"
struct runtime__readS16At0x4_005BCEF8Layout {
    char pad0[0x4];
    s16 unk4;
};

extern "C" s16 runtime__readS16At0x4_005BCEF8(struct runtime__readS16At0x4_005BCEF8Layout *object) {
    return object->unk4;
}
