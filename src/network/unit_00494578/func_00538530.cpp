#include "stream_record.h"
extern "C" int func_00538530(void *ring, unsigned *out) {
    ByteStream *s = (ByteStream *)ring;
    if (s == 0) return 2;
    if (out == 0) return 2;
    *out = s->used;
    return 0;
}
