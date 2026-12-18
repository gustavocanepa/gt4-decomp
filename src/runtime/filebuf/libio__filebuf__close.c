/* libio (GNU iostream library, gcc 2000-10-03 snapshot): filebuf::close.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 _IO_file_close_it();                                /* extern */

s32 libio__filebuf__close(s32 arg0) {
    return (_IO_file_close_it() != 0) ? 0 : arg0;
}
