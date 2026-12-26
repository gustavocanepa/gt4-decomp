#include "datagram_socket.h"
#include "types.h"
extern "C" s32 func_0052E158(MessageQueue *q, u32 *out) {
    if (!out) return 2;
    *out = q->size - q->used;
    if ((s32)*out < 0) *out = 0;
    return 0;
}
