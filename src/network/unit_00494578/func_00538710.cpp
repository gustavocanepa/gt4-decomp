#include "types.h"

#include "stream_record.h"

extern "C" s32 func_00538710(void *ring, s32 *out) {
    ByteStream *p = (ByteStream *)ring;
    s32 ret = 2;
    s32 f = (p != 0);
    if (p != 0) {
        if (out != 0) {
            u32 v = p->head;
            if (v < p->tail || p->used == 0 || v == 0) {
                *out = 0;
            } else {
                *out = f;
            }
            ret = 0;
        }
    }
    return ret;
}
