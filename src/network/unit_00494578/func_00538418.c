#include "types.h"
#include "stream_record.h"
void *memcpy(void *, const void *, unsigned int);

s32 func_00538460(void *, s32, char *);            /* extern */

s32 func_00538418(void *ring, s32 arg1) {
    ByteStream *arg0 = (ByteStream *)ring;
    if (arg0 == 0) {
        return 2;
    }
    if ((arg1 != 0) && (arg0->target == 0)) {
        return 0xC9;
    }
    return func_00538460(arg0, arg1, arg0->target);
}
