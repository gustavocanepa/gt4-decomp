#include "datagram_socket.h"
extern "C" QueuedMessage *func_0052DD60(MessageQueue *);
extern "C" int func_0052D5A8(MessageQueue *, QueuedMessage *, MessageBuffers *) throw();
extern "C" int func_0052D7E8(MessageQueue *q, MessageBuffers *arg) {
    if (!q || !q->buffer || !q->head || !q->size) return 2;
    QueuedMessage *n = func_0052DD60(q);
    if (!n) return 300;
    int r = func_0052D5A8(q, n, arg);
    if (r) return r;
    n = func_0052DD60(q);
    if (!n) return 300;
    QueuedMessage *next = n->next;
    if (next) {
        q->head = next;
        n->next = next->next;
        next->next = n;
    }
    if (q->position == q->size) q->position = 0;
    return 0;
}
