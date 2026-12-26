#include "datagram_socket.h"
#include "types.h"
extern "C" s32 func_0052E188(MessageQueue *r, u32 *out) {
    s32 ret = 2;
    if (out != 0) {
        u32 b = r->position;
        u32 a = r->word0;
        if (a < b) {
            *out = r->size - b;
        } else if (b < a) {
            *out = a - b;
        } else {
            *out = 0;
        }
        ret = 0;
    }
    return ret;
}
