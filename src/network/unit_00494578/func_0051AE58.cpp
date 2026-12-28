#include "sync_entry.h"

extern "C" void func_005310D0(SyncSession *,int);
extern "C" int func_0051AE58(SyncSession *o,int unused,int peer,void *payload) {
    unsigned index = peer;
 int *value = (int *)payload;
 int out=0x100;
 if(!o) return 4;
 if(index>=0x40) return 4;
 SyncState *g=D_0064B4B4;
 if(o!=g->session) return 4;
 SyncPeer *s=o->localPeer;
 if(!s) return 4;
 if(g->f30(&out,o)!=0) return 4;
 if(out!=0x100) {
  s->word1C=*value;
  func_005310D0(o,-1);
 }
 return 4;
}
