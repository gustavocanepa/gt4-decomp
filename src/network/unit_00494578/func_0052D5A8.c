/* Appends a packet's pieces to a ring-buffer message queue: into the current message when it is
 * empty, otherwise as a new chained message. The size-check failure is a goto to a label after the
 * final return: an inline `return 0x12D` makes sched1 hoist the $v0 store above the compare. */
#include "datagram_socket.h"
int func_0052E188(MessageQueue *, unsigned int *);
int func_0052E230(MessageQueue *, QueuedMessage **, unsigned int);
void *func_005A4724(void *, const void *, int);

static inline void copy(char *dst, MessageBuffers *pkt) {
    int i;
    for (i = pkt->count - 1; i >= 0; i--) {
        if (pkt->entries[i].data && pkt->entries[i].size) {
            func_005A4724(dst, pkt->entries[i].data, pkt->entries[i].size);
            dst += pkt->entries[i].size;
        }
    }
}

int func_0052D5A8(MessageQueue *q, QueuedMessage *out, MessageBuffers *pkt) {
    unsigned int room = 0;
    int r;
    if (q == 0 || q->buffer == 0 || q->head == 0 || q->size == 0)
        return 2;
    if (out == 0)
        return 2;
    if (pkt == 0)
        return 2;
    if ((unsigned int)pkt->size == 0)
        return 2;
    if (out->size == 0) {
        r = func_0052E188(q, &room);
        if (r != 0)
            return r;
        {
            unsigned int t = (unsigned int)pkt->size;
            if (room < t)
                goto toobig;
            out->size = t;
        }
        out->next = 0;
        copy((char *)out->data, pkt);
        q->position += ((unsigned int)pkt->size + 3) & ~3;
        q->used += ((unsigned int)pkt->size + 3) & ~3;
    } else {
        QueuedMessage *m;
        r = func_0052E230(q, &out, (unsigned int)pkt->size + 8);
        if (r != 0)
            return r;
        m = (QueuedMessage *)((char *)q->buffer + q->position);
        m->size = (unsigned int)pkt->size;
        m->next = out->next;
        copy((char *)m->data, pkt);
        out->next = m;
        q->position += (((unsigned int)pkt->size + 3) & ~3) + 8;
        q->used += (((unsigned int)pkt->size + 3) & ~3) + 8;
    }
    if (q->position == q->size)
        q->position = 0;
    return 0;
toobig:
    return 0x12D;
}
