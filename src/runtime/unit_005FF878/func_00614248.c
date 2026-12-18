/* libio (GNU iostream library, gcc 2000-10-03 snapshot): an out-of-line (linkonce) copy of an inline function or member of libio's classes, from the block of such copies libio's objects brought (0x614068-0x616370, grouped by class around each class's type_info function).
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

s32 libio__ostream__do_osfx();                            /* extern */

s32 func_00614248(void **arg0) {
    if (M2C_FIELD(*arg0, s64 *, 0x10) & 0x6000) {
        libio__ostream__do_osfx();
    }
}
