#include "sync_entry.h"

extern "C" SyncPeer *func_00535C88(SyncSession *, unsigned);
extern "C" PlayerRange *func_0051B8A8(void *, unsigned);
extern "C" void func_005310D0(SyncSession *, unsigned);
extern "C" int func_00518B58(SyncSession *, int) throw();
extern "C" void func_00518E68(SyncSession *, int) throw();
extern "C" int func_00534990(SyncSession *, int);
extern "C" void func_0051B018(SyncSession *, unsigned, int, int);
extern "C" void func_00519BA0(SyncSession *o,int unused1,int unused2,int unused3) {
 int count=0;
 unsigned selected=256;
 SyncCompletionEvent ev;
 if (!o) return;
 if (o->word14C) return;
 if ((unsigned)(D_0064B4B4->mode11C-1)>=2) return;
 for (unsigned i=0;i<64;i++) {
  SyncPeer *n=func_00535C88(o,i);
  if (n && n->word20) {
   int state=n->state;
   if (state==0) return;
   if (state==5) return;
   if (state==3) { if ((selected ^ 256)==0) selected=i; }
   if ((state ^ 4)==0) count++;
  }
 }
 if (count) return;
 if (selected!=(unsigned)o->id) return;
 PlayerRange *r=func_0051B8A8(o,selected);
 if (!r) {
  o->peers[selected]->state=SYNC_PEER_2;
  func_005310D0(o,-1);
  if (D_0064B4B4->onComplete) {
   ev.context=D_0064B4B4->completionContext; ev.code=22;
   D_0064B4B4->onComplete(&ev);
   D_0064B4B4->onComplete=0;
   D_0064B4B4->completionContext=0;
   return;
  }
 }
 o->peers[selected]->state=SYNC_PEER_5;
 o->peers[selected]->word1C=1;
 func_00518B58(o,selected);
 func_005310D0(o,-1);
 r->entryStart=0; r->start=0;
 D_0064B4B4->status108=1;
 func_00534990(o,1);
 func_00518E68(o,selected);
 if (D_0064B4B4->onComplete) {
  ev.context=D_0064B4B4->completionContext; ev.code=0;
  D_0064B4B4->onComplete(&ev);
  D_0064B4B4->onComplete=0;
  D_0064B4B4->completionContext=0;
 }
 for (unsigned i=0;i<64;i++) {
  SyncPeer *n=func_00535C88(o,i);
  if(n && n->word20 && n->state==3 && selected!=i)
   func_0051B018(o,i,n->word10,n->word14);
 }
}
