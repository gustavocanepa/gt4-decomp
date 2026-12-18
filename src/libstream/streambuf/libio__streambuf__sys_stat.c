/* libio (GNU iostream library, gcc 2000-10-03 snapshot): streambuf::sys_stat.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 *runtime__readWordFromimpure_ptr();                               /* extern */

s32 libio__streambuf__sys_stat(void) {
    *runtime__readWordFromimpure_ptr() = 5;
    return -1;
}
