#include "datagram_socket.h"

struct Data { PeerAddress from; int port; };
union Word { unsigned char b[2]; unsigned short h; };
struct Header { Word low, high; unsigned short extra; };
struct Entry { void *ptr; int len; };
struct Table { Entry e[8]; int total, count; };
extern "C" QueuedMessage *func_0052DD98(MessageQueue *);
extern "C" int func_0052D5A8(MessageQueue *, QueuedMessage *, Table *) throw();
static inline void add(Table *t, void *p, int len) {
    if (t->count < 8) {
        t->e[t->count].ptr = p;
        t->e[t->count].len = len;
        t->total = t->total + len;
        t->count = t->count + 1;
    }
}
/* Queues a record that came from an address without a peer, followed by that address and port. Returns
 * 3 when the queue is not set up. The queue's own result is not returned explicitly, although
 * func_0052B6A0 tests this function's result. */
extern "C" int func_0052C9B0(DatagramSocket *socket, unsigned char *p, PeerAddress from, int port) {
    Data d;
    Table t;
    Header h;
    d.from = from;
    d.port = port;
    h.high.b[0] = p[0]; h.high.b[1] = p[1];
    h.low.b[0] = p[0]; h.low.b[1] = p[1];
    h.low.h &= 0x7ff;
    h.high.h &= 0xf800;
    if (h.high.h & 0x6000) h.extra = 4; else h.extra = 2;
    t.count = 0; t.total = 0;
    add(&t, p, h.extra + h.low.h);
    if (t.count < 8) {
        t.e[t.count].ptr = &d;
        t.e[t.count].len = 12;
        t.total += 12;
        t.count++;
    }
    QueuedMessage *n = func_0052DD98(&socket->received);
    if (!n) return 3;
    func_0052D5A8(&socket->received,n,&t);
}
