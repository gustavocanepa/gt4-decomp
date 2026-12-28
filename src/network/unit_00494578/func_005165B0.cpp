#include "sync_entry.h"

typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
extern "C" {
int func_00518B58(SyncSession*,int); int func_00518D28(SyncSession*); void func_00518E68(SyncSession*,unsigned int);
PlayerRange *func_0051B968(void*,u32); void func_005310D0(SyncSession*,u32);
u32 func_00531CA8(); int func_00532588(void *, int, int, int, const void *);
int func_00534990(SyncSession*,int); void func_00535298(); SyncPeer *func_00535C88(SyncSession*,u32);
int func_00536568(int); void func_005A6AB0(void*,void*,int) throw();
int func_005165B0(SyncStartConfig *in) {
 u8 message[4];
 int r=0x17;
 if(!in) return r;
 r=0x26; if(!in->valid) return r;
 SyncSession *o=in->session;
 r=0x17; if(!o) return r;
 if(in->entryCount>0x1000U) return r;
 if(in->streamCount>0x200U) return r;
 SyncState *g=&D_00854038;
 r=0x10; if(g->session) return r;
 r=15; if(o->word158==4) return r;
 r=0x17; if(o->word144!=1) return r;
 g->completionContext=in->completionContext;
 SyncState *global=D_0064B4B4;
 global->onPlayer=in->onPlayer;
 global->playerContext=in->playerContext;
 global->word114=0;
 global->entryCount=0;
 global->onHost=in->onHost;
 global->hostContext=in->hostContext;
 o->onHolder=in->onHolder;
 o->holderContext=in->holderContext;
 o->acceptHolder=in->acceptHolder;
 o->acceptContext=in->acceptContext;
 global->mode11C=in->mode;
 global->session=o;
 g->onComplete=in->onComplete;
 PlayerRange *w=func_0051B968(o,o->id);
 r=0x16; if(!w) return r;
 int id=o->id;
 r=8; if(id==0x100) return r;
 SyncPeer *p=o->localPeer;
 r=0x17; if(!p) return r;
 int count=o->peerCount;
 p->state=SYNC_PEER_3;
 int i=0;
 if(count>0) do {
  p=func_00535C88(o,i);
  if(p && p->word20 && i!=id) p->state=SYNC_PEER_0;
 } while(++i<o->peerCount);
 w->entryStart=0x1000;
 w->entryCount=(u16)in->entryCount;
 w->start=0x200;
 w->count=(u16)in->streamCount;
 func_005A6AB0(w->name,in->text,11);
 w->name[11]=0;
 p=o->localPeer;
 r=0x17; if(!p) return r;
 p->word10=in->entryCount;
 p->word14=in->streamCount;
 int sent=0;
 message[0]=3;
 message[1]=func_00536568(o->id);
 message[2]=(u8)in->entryCount;
 message[3]=(u8)in->streamCount;
 for(i=0;i<o->peerCount;i++) {
  p=func_00535C88(o,i);
  if(p && p->word20 && i!=id) { sent++; func_00532588(o,i,21,4,message); }
 }
 p=o->localPeer;
 r=0x17; if(!p) return r;
 if(!(sent | o->word14C)) {
  p->state=SYNC_PEER_5;
  p->word1C=1;
  r=func_00518B58(o,id);
  if(r) return r;
  w->entryStart=0;
  w->start=0;
  D_0064B4B4->status108=1;
  func_00534990(o,1);
  func_00518E68(o,id);
 }
 if(!D_00854038.onComplete) {
  u32 deadline=func_00531CA8()+30000;
  while(!D_0064B4B4->word10C) {
   func_00535298();
   if(deadline<func_00531CA8()) {
    goto timedout;
   }
  }
  return D_0064B4B4->word10C ? 0 : 7;
 }
 return 0;
timedout:
 p->state=SYNC_PEER_2;
 func_005310D0(o,-1);
 func_00518D28(o);
 return 14;
}
}
