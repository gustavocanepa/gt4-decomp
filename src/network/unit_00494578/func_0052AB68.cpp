#include "datagram_socket.h"
extern "C" QueuedMessage *func_0052DD98(MessageQueue *);
extern "C" int func_0052D5A8(MessageQueue *, QueuedMessage *, MessageBuffers *);
extern "C" void *func_005A48D8(void *, int, unsigned);

extern "C" int func_0052AB68(void *a0, MessageQueue *arg1, MessageBuffers *q, unsigned short a3, int t0) {
    char hdr[16];
    MessageBuffers g;
    int sp60;
    sp60 = t0;
    func_005A48D8(hdr, 0, 0x10);
    *(unsigned short *)(hdr + 0xC) = a3;
    char *qlp = (char *)q + 4;
    if (q->count < 8) {
        q->entries[q->count].data = hdr;
        q->entries[q->count].size = 0x10;
        q->size = q->size + 0x10;
        q->count = q->count + 1;
    }
    g.count = 0;
    g.size = 0;
    char *glp = (char *)&g.entries[0].size;
    char *gbp = (char *)&g;
    *(int *)glp = 4;
    *(void **)gbp = &sp60;
    g.size = g.size + 4;
    g.count = g.count + 1;
    int i = 0;
    if (q->count > 0) {
        do {
            int c = g.count;
            if (c < 8) {
                g.entries[c].data = q->entries[i].data;
                int len = q->entries[i].size;
                g.entries[c].size = len;
                g.size = g.size + len;
                g.count = g.count + 1;
            }
            i++;
        } while (i < q->count);
    }
    q->count = q->count - 1;
    q->size = q->size - q->entries[q->count].size;
    QueuedMessage *node = func_0052DD98(arg1);
    if (!node) return 3;
    return func_0052D5A8(arg1, node, (MessageBuffers *)gbp) == 0 ? 0 : 3;
}
