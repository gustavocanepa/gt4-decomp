#include "datagram_socket.h"
extern "C" int func_0052DE00(MessageQueue *, QueuedMessage **) throw();
extern "C" int func_0052E158(MessageQueue *, unsigned *) throw();
extern "C" int func_0052E188(MessageQueue *, unsigned *) throw();
extern "C" int func_0052E1D8(MessageQueue *, unsigned *) throw();
extern "C" int func_0052E230(MessageQueue *r, QueuedMessage **arg1, unsigned n) {
    unsigned total;
    unsigned tail;
    tail = 0;
    total = 0;
    int result = func_0052E158(r, &total);
    if (result) return result;
    if (total < n) return 301;
    result = func_0052E188(r, &tail);
    if (result) return result;
    if (tail >= n) goto done;
    result = func_0052E1D8(r, &total);
    if (result) return result;
    if (total - tail >= n) {
        r->position = 0;
    } else {
        result = func_0052DE00(r, arg1);
        if (result) return result;
    }
done:
    return 0;
}
