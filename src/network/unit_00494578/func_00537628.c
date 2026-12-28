#include "sync_entry.h"
#include "sync_chunk.h"
SyncChunkEntry *func_00537C20(SyncSession *,int,SyncChunkPacket *);
void *func_005A4724(void *,const void *,unsigned int);
void func_0053A7B8(void *);
int func_0053A510(unsigned int,unsigned int,SyncMessageHandler *);
void func_00531738(void *);
int func_00537628(SyncSession *a,int b,int c,void *payload) {
    SyncChunkPacket *packet = (SyncChunkPacket *)payload;
    SyncMessageHandler cb;
    int complete = 1;
    SyncChunkEntry *item;
    unsigned int n, i;
    if (!a) return -1;
    item = func_00537C20(a,c,packet);
    if (item) {
        func_005A4724(item->data + packet->offset,packet->data,packet->size);
        item->total += packet->size;
        func_0053A7B8(&item->word20);
        item->flags[packet->index] = 1;
        n = item->count;
        for (i = 0; i < n; i++) {
            if (item->flags[i] == 0) { complete = 0; break; }
        }
        if (complete) {
            cb = 0;
            func_0053A510(packet->row,packet->column,&cb);
            if (cb) cb(a,b,c,item->data);
            func_00531738(&item->data);
            func_00531738(&item->flags);
            item->state = 0;
        }
    }
    return packet->size + 20;
}
