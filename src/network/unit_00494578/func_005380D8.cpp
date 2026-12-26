/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "stream_record.h"
extern "C" int func_00538530(void *, unsigned *);
extern "C" int func_00538418(void *, int) throw();
extern "C" int func_005380D8(void *ring, unsigned n) {
    ByteStream *o = (ByteStream *)ring;
    unsigned avail = 0;
    int result = 2;
    if (o == 0) return result;
    if (n != 0) {
        result = func_00538530(o, &avail);
        if (result != 0) return result;
        result = 200;
        if (avail >= n) {
        unsigned remain = o->capacity - o->head;
        if (n < remain) o->head += n;
        else o->head = n - remain;
        o->used -= n;
        } else return result;
        result = func_00538418(o, 0);
        if (result != 0) return result;
    }
    return 0;
}
