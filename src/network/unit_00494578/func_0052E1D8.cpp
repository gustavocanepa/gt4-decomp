#include "datagram_socket.h"
#include "types.h"
extern "C" s32 func_0052E1D8(MessageQueue *r, u32 *out) {
    s32 ret = 2;
    if (out != 0) {
        u32 a = r->word0;
        u32 b = r->position;
        if (a < b) {
            *out = r->size - b + a;
        } else if (b < a) {
            *out = a - b;
        } else {
            *out = 0;
        }
        ret = 0;
    }
    return ret;
}
