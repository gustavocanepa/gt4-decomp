#include "types.h"

#include "stream_record.h"

extern "C" s32 func_00538558(void *ring, unsigned *out) {
    ByteStream *p = (ByteStream *)ring;
    s32 ret = 2;
    if (p != 0 && out != 0) {
        if (p->used != 0) {
            u32 a = p->head;
            u32 b = p->tail;
            if (a < b) {
                *out = b - a;
            } else {
                *out = p->capacity - a;
            }
        } else {
            *out = 0;
        }
        ret = 0;
    }
    return ret;
}
