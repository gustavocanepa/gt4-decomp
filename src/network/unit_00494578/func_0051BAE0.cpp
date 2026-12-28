#include "sync_entry.h"

struct Request { char id; char pad[7]; unsigned short a,b,c,d,e; char pad2[4]; char data[12]; };
extern "C" int func_00536568(int);
extern "C" int func_005A6AB0(void *,void *,int) throw();
extern "C" int func_00532588(void *, int, int, int, const void *);
extern "C" int func_0051BAE0(SyncSession *o,int index) {
 Request req;
 PlayerRange *r=0;
 if((unsigned)(index+1)>=0x41) return 0x17;
 if(o==0) return 8;
 SyncPeer *status=o->localPeer;
 if(status==0) return 8;
 SyncState **ctx=&D_0064B4B4;
 if(*ctx) r=(*ctx)->f48(o,o->id);
 if(r!=0) {
 if(*ctx!=0) {
 if((unsigned)(status->state-4)<2) {
 req.id=func_00536568(o->id);
 req.a=r->word4;
 req.b=r->entryStart;
 req.c=r->entryCount;
 req.d=r->start;
 req.e=r->count;
 func_005A6AB0(req.data,r->name,12);
 func_00532588((*ctx)->session,index,15,0x24,&req);
 return 0;
 }
 return 0x15;
 }
 return 0x15;
 }
 return 0x15;
}
