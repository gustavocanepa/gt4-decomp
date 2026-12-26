/* Re-inserts the buffer chain of a queue object: after validating the object (returns 2 if any of its fields +8/+0x10/+0x14 is empty), the 0x18-byte header is saved, cleared and re-initialised through func_0052D448; the node list that the header used to hold (nodes of {len, next} followed by their data) is then walked and each node is pushed back with func_0052D5A8 as a one-element gather list. If the caller's cursor *arg1 points at a node that was moved, it is updated to the node's new address. The saved header is restored when the re-init fails. The names are descriptive of the pattern; the owning subsystem is not determined. */
#include "datagram_socket.h"
extern "C" int func_0052D448(MessageQueue *, unsigned int) throw();
extern "C" void func_0052D4E0(MessageQueue *) throw();
extern "C" int func_0052D5A8(MessageQueue *, QueuedMessage *, MessageBuffers *) throw();
extern "C" QueuedMessage *func_0052DD98(MessageQueue *) throw();
extern "C" void *func_005A48D8(void *, int, unsigned int);

extern "C" int func_0052DE00(MessageQueue *queue, QueuedMessage **cursor) {
    MessageQueue oldHeader;
    if (queue == 0 || queue->buffer == 0 || queue->head == 0 || queue->size == 0) return 2;
    oldHeader = *queue;
    func_005A48D8(queue, 0, 0x18);
    int status = func_0052D448(queue, oldHeader.size);
    QueuedMessage *node = oldHeader.head;
    if (status != 0) {
        *queue = oldHeader;
        return status;
    }
    if (node != 0) {
        do {
            QueuedMessage *newNode = func_0052DD98(queue);
            MessageBuffers gather; gather.init();
            int slot = gather.count;
            gather.entries[slot].data = node ? node->data : 0;
            gather.entries[slot].size = node ? node->size : 0;
            int total = gather.size;
            if (node) total += node->size;
            gather.size = total;
            gather.count = gather.count + 1;
            func_0052D5A8(queue, newNode, &gather);
            if (cursor != 0 && node == *cursor) *cursor = func_0052DD98(queue);
            node = node->next;
        } while (node != 0);
    }
    func_0052D4E0(&oldHeader);
    return 0;
}
