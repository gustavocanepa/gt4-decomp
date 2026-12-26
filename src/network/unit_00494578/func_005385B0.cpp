#include "stream_record.h"
extern "C" int func_005385B0(void *ring, unsigned *out) {
    ByteStream *s = (ByteStream *)ring;
    if (!s) return 2;
    if (!out) return 2;
    *out = s->capacity - s->used;
    return 0;
}
