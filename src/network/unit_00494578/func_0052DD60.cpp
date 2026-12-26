#include "datagram_socket.h"
extern "C" QueuedMessage *func_0052DD60(MessageQueue *arg0) {
    QueuedMessage *head;
    if (arg0 != 0) {
        if (arg0->buffer != 0) {
            head = arg0->head;
            if (head != 0) {
                if (arg0->size != 0) return head;
            }
        }
    }
    return 0;
}
