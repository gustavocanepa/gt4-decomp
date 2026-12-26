#include "datagram_socket.h"
static inline QueuedMessage *next(QueuedMessage *n) { return n ? n->next : 0; }
extern "C" QueuedMessage *func_0052DD98(MessageQueue *self) {
    QueuedMessage *result = 0;
    if (self && self->buffer && self->head && self->size) {
        result = self->head;
        QueuedMessage *p = result;
        do { result = p; p = next(result); } while (p);
    }
    return result;
}
