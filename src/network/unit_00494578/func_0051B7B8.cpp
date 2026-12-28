#include "sync_entry.h"

extern "C" int func_0051B7B8(unsigned *out, void (*onData)(int,unsigned,const char *,unsigned), int (*onClose)(int,unsigned char), void *hosted) {
    if (!(D_0064B4B4->streamTypeCount < 0x10)) return 0x16;
    if (out == 0) return 0x17;
    *out = -1;
    SyncState *m = D_0064B4B4;
    unsigned c = m->streamTypeCount;
    *out = c;
    SyncState *m2 = D_0064B4B4;
    m->onStreamData[c] = onData;
    m->onStreamClose[c] = onClose;
    m->hostedStreams[c] = hosted;
    m2->streamTypeCount++;
    return 0;
}
