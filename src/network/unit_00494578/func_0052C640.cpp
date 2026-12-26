#include "datagram_socket.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

union Word { u8 b[2]; u16 h; };
struct Work { Word low, high; u16 extra; Word flags; Word other; int sent; int queued; };
struct Entry { void *ptr; int len; };
struct Table { Entry e[8]; int total, count; };
extern "C" int func_0052CCD0(DatagramPeer *, u8 *, int *);
extern "C" int func_0052CC90(DatagramSocket *, DatagramPeer *, u8 *);
extern "C" u16 func_00528770(u8 *);
extern "C" QueuedMessage *func_0052DD60(MessageQueue *);
extern "C" QueuedMessage *func_0052DD98(MessageQueue *);
extern "C" int func_0052D5A8(MessageQueue *, QueuedMessage *, Table *);
extern "C" int func_0052D7E8(MessageQueue *, Table *);

static inline void add(Table *t, void *p, int len) {
    if (t->count < 8) {
        t->e[t->count].ptr = p;
        t->e[t->count].len = len;
        t->total = t->total + len;
        t->count = t->count + 1;
    }
}

static inline u8 *data(QueuedMessage *n) {
    return n ? n->data : 0;
}

/* The address of `field`, plus an offset that is zero for every v <= mask (known to combine
   through nonzero bits, not to cse). See the note in func_0052C640. */
#define SLOT(T, field, v, mask) (*(T *)((char *)&(field) + (((v) | (mask)) - (mask))))

extern "C" int func_0052C640(DatagramSocket *socket, u8 *p, DatagramPeer *peer) {
    Table t;
    Work w;
    QueuedMessage *best = 0;
    int result;
    QueuedMessage *n;
    int r;

    w.high.b[0] = p[0]; w.high.b[1] = p[1];
    w.low.b[0] = p[0]; w.low.b[1] = p[1];
    u16 *pl = &w.low.h;
    int *pq = &w.queued;
    int len = w.low.h & 0x7ff;

    /* Scheduling ghosts (no code is emitted for the four statements marked GHOST).
       Retail issues `sw zero,0x5C(sp)` before `sh low,0x50(sp)`. sched1 prefers the low store
       (its source dies there: register-pressure weight -1) unless the masked low is still live,
       and sched2 only keeps sched1's order (luid). Each GHOST is a store of the value its slot
       already holds, written through an address that only combine folds to sp+N, so that cse1
       and flow keep it; reload_cse then deletes it as a no-op set. They exist only between
       combine and reload: the repeated low store keeps `len` alive past the real one, the
       repeated zero stores give the two real ones as many dependents as the low store, and the
       self-copy of `sent` takes the one free memory slot at clock 0. */
    SLOT(int, w.sent, len, 0x7ff) = SLOT(int, w.sent, len, 0xfff);   /* GHOST */
    w.queued = 0;
    w.sent = 0;
    w.low.h = len;
    *pl = len;                                                       /* GHOST */
    int high = w.high.h & 0xf800;
    w.high.h = high;
    *pq = 0;                                                         /* GHOST */
    SLOT(int, w.sent, len, 0x1fff) = 0;                              /* GHOST */
    if (high & 0x6000) w.extra = 4; else w.extra = 2;
    t.count = 0; t.total = 0;
    add(&t, p, w.extra + w.low.h);
    result = func_0052CCD0(peer, p, &w.sent);
    w.flags.b[0] = p[0]; w.flags.b[1] = p[1];
    w.flags.h &= 0xf800;
    if (w.sent == 0) {
        if (w.flags.h & 0x4000) {
            u16 seq = func_00528770(p);
            n = func_0052DD60(&peer->receiveQueue);
            for (; n; n = n->next) {
                if (n->size) {
                    u8 *q = data(n);
                    w.other.b[0] = q[0]; w.other.b[1] = q[1];
                    w.other.h &= 0xf800;
                    u16 seq2 = func_00528770(q);
                    if (w.other.h & 0x4000) {
                        if ((short)(seq2 - seq) > 0 && ((seq2 < 0x7fff && seq < 0x7fff) ||
                                                        (seq2 >= 0x7fff && seq >= 0x7fff))) {
                            if (best) {
                                if (peer->receiveQueue.size - peer->receiveQueue.used < 0x5ab) return result;
                                r = func_0052D5A8(&peer->receiveQueue, best, &t);
                                if (r) return r;
                            } else {
                                if (seq != peer->sequence + 1) {
                                    if (peer->receiveQueue.size - peer->receiveQueue.used < 0x5ab) return result;
                                }
                                r = func_0052D7E8(&peer->receiveQueue, &t);
                                if (r) return r;
                            }
                            w.queued = 1;
                            break;
                        } else {
                            best = n;
                        }
                    }
                }
            }
            if (w.queued == 0) {
                if (peer->receiveQueue.size - peer->receiveQueue.used >= 0x5ab) {
                    n = func_0052DD98(&peer->receiveQueue);
                    if (!n) return 3;
                    r = func_0052D5A8(&peer->receiveQueue, n, &t);
                    if (r) return r;
                } else {
                    return result;
                }
            }
            result = func_0052CC90(socket, peer, p);
        } else {
            if (peer->receiveQueue.size - peer->receiveQueue.used >= 0x5ab) {
                if (w.flags.h & 0x2000) {
                    peer->unorderedSequence = func_00528770(p);
                    if (peer->unorderedSequence == 0xffff) peer->unorderedSequence = 0;
                }
                n = func_0052DD98(&peer->receiveQueue);
                if (!n) return 3;
                r = func_0052D5A8(&peer->receiveQueue, n, &t);
                if (r) return r;
            }
        }
    } else if (w.flags.h & 0x4000) {
        result = func_0052CC90(socket, peer, p);
    }
    return result;
}
