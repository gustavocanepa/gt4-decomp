/* libio (GNU iostream library, gcc 2000-10-03 snapshot): stdiobuf::sys_close.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
#include "types.h"
#include "gt4/stdiobuf.h"
void *memcpy(void *, const void *, unsigned int);

s32 fclose(s32);                         /* extern */

void libio__stdiobuf__sys_close(struct stdiobuf *arg0) {
    fclose(arg0->unk58);
    arg0->unk58 = 0;
}
