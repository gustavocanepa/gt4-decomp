#include "stream_record.h"
extern "C" int func_005385B0(void *, unsigned *) throw();
extern "C" int func_005386A0(void *ring, unsigned char **out) {
    ByteStream *o = (ByteStream *)ring;
    int r = 2;
    unsigned v = 0;
    if (o == 0) return r;
    if (out == 0) return r;
    r = func_005385B0(o, &v);
    if (r != 0) return r;
    if (v != 0) {
        unsigned v_b = o->tail;
        *out = (unsigned char *)o->data + v_b;
    } else {
        return 200;
    }
    return 0;
}
