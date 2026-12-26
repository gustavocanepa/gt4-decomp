/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "stream_record.h"
extern "C" int func_005385B0(void *, unsigned *);
extern "C" int func_00538418(void *, int) throw();
extern "C" int func_00538180(void *ring, unsigned size) {
    ByteStream *s = (ByteStream *)ring;
    unsigned avail = 0;
    int result = 2;
    if (s == 0) return result;
    if (size != 0) {
        result = func_005385B0(s, &avail);
        if (result != 0) return result;
        result = 200;
        if (avail >= size) {
            unsigned tail = s->capacity - s->tail;
            if (size < tail) s->tail += size;
            else s->tail = size - tail;
            s->used += size;
        } else return result;
        result = func_00538418(s, 0);
        if (result != 0) return result;
    }
    return 0;
}
