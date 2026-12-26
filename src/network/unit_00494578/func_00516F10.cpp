#include "types.h"
#include "sync_entry.h"
#include "player_range.h"
extern "C" StreamRecord *func_00515EE8(unsigned int) throw();
extern "C" PlayerRange *func_0051B8A8(void *,u32);
extern "C" char *func_005316F8(unsigned);
extern "C" void func_00531738(void *);
extern "C" int func_00537FC8(void *,unsigned,char *);
extern "C" int func_00516F10(int *out,int n,int length,u32 channel,int flag,int value,int kind,int a,int b) {
 if(!out) return 23;
 *out=-1;
 if(n<0) return 23;
 if(length<0) return 23;
 SyncState *g=&D_00854038;
 SyncSession *obj=g->session;
 if(!obj) return 15;
 if(channel>=g->streamTypeCount) return 23;
 if(obj->id==256) return 21;
 PlayerRange *pool=func_0051B8A8(obj,obj->id);
 if(!pool) return 21;
 if(pool->count==0) return 20;
 for(u32 i=0;i<pool->count;) {
  int index=i+pool->start;
  i++;
  StreamRecord *r=func_00515EE8(index);
  if(!r) return 20;
  if(r->state==2) continue;
  r->base=func_005316F8(n);
  if(!r->base) { r->state=0; return 22; }
  if(func_00537FC8(&r->stream,n,r->base)) { func_00531738(&r->base); return 20; }
  r->state=2;
  u32 buffer=(u32)r->base;
  r->setting=a;
  r->sender=obj->id;
  r->rate=length;
  r->type=channel;
  r->buffered=flag;
  r->chunk=b;
  r->end=(char *)(buffer+n);
  r->cursor=(char *)buffer;
  r->attribute1=kind;
  r->owner=value;
  r->closing=0;
  r->stamp=0;
  r->word1C=0;
  if(value==-1) r->viaHost=1; else r->viaHost=0;
  *out=index;
  return 0;
 }
 return 20;
}
