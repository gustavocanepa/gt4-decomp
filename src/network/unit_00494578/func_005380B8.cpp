#include "types.h"

#include "stream_record.h"

extern "C" s32 func_005380B8(void *ring) {
    ByteStream *arg0 = (ByteStream *)ring;
    s32 var_v0;

    var_v0 = 2;
    if (arg0 != 0) {
        arg0->head = 0;
        var_v0 = 0;
        arg0->tail = 0;
        arg0->used = 0;
    }
    return var_v0;
}
