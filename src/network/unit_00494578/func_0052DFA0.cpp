/* Variant of func_0052DE00 that rebuilds the queue object arg0 with a new size arg1: returns 2 for an invalid object, 300 when arg1 is smaller than the current size field (+0xC), otherwise saves and clears the 0x18-byte header, re-initialises it for arg1 (func_0052D448; restores the old header on error) and pushes every node of the old chain back as a one-element gather list. Unlike func_0052DE00 it has no cursor to fix up. Meaning of the object (some buffer queue) is not determined. */
#include "datagram_socket.h"
extern "C" int func_0052D448(MessageQueue *, unsigned int) throw();
extern "C" void func_0052D4E0(MessageQueue *) throw();
extern "C" int func_0052D5A8(MessageQueue *, QueuedMessage *, MessageBuffers *) throw();
extern "C" QueuedMessage *func_0052DD98(MessageQueue *) throw();
extern "C" void *func_005A48D8(void *, int, unsigned int) throw();

extern "C" int func_0052DFA0(MessageQueue *queue, unsigned newSize) {
    MessageQueue oldHeader;
    if (queue == 0 || queue->buffer == 0 || queue->head == 0 || queue->size == 0) return 2;
    if (newSize < queue->used) return 300;
    oldHeader = *queue;
    func_005A48D8(queue, 0, 0x18);
    int status = func_0052D448(queue, newSize);
    if (status != 0) {
        *queue = oldHeader;
        return status;
    }
    QueuedMessage *node = oldHeader.head;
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
            node = node->next;
        } while (node != 0);
    }
    func_0052D4E0(&oldHeader);
    return 0;
}
