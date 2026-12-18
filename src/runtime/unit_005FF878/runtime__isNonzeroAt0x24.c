/* libio (GNU iostream library, gcc 2000-10-03 snapshot): an out-of-line (linkonce) copy of an inline function or member of libio's classes, from the block of such copies libio's objects brought (0x614068-0x616370, grouped by class around each class's type_info function).
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00615648_arg0 {
    char pad0[0x24];
    s32 unk24;
};

s32 runtime__isNonzeroAt0x24(struct func_00615648_arg0 *arg0) {
    return arg0->unk24 != 0;
}
