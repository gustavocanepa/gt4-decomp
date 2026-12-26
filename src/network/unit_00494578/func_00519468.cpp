#include "player_range.h"
#include "stream_record.h"
#include "sync_entry.h"
/* Slot of one player in the session. */
struct Entry {int a,b,start,len;unsigned pos,count;};
extern signed char D_00862670[];
extern "C" Entry* func_00535C88(SyncSession *,int);
extern "C" PlayerRange* func_0051B8A8(void *,unsigned);
extern "C" int func_00515F98(int*,SyncSession *) throw();
extern "C" int func_00519748(SyncSession *,int,int*);
extern "C" SyncEntry* func_00515DD8(unsigned) throw();
extern "C" StreamRecord* func_00515EC8(unsigned) throw();
extern "C" void func_00516030(int,int,unsigned) throw();
extern "C" int func_00516130(int) throw();
extern "C" void func_00531738(void *);
extern "C" void func_0051B9B8(void *,unsigned);
extern "C" void func_00519468(SyncSession *obj,int idx){
 SyncPlayerEvent event;int value;int i=0x100;int result=i;
 if(!obj)return;
 void *node=&D_00854038;
 if(obj!=((SyncState*)node)->session)return;
 Entry *e=func_00535C88(obj,idx);if(!e)return;
 e->len=2;e->pos=0;e->count=0;
 PlayerRange *entry=func_0051B8A8(obj,idx);if(!entry)return;
 func_00515F98(&value,obj);result=value;
 if(idx==value){if(func_00519748(obj,idx,&result))return;if(result==i)return;}
 SyncState *c=D_0064B4B4;
 if(c->onPlayer){event.context=c->playerContext;event.type=1;event.session=obj;event.player=idx;c->onPlayer(&event);}
 i=0;
 if(i<((SyncState*)node)->entryCount){SyncState *ctx=(SyncState*)node;int invalid=-1;signed char *p=ctx->states;do{
  if(*p==SYNC_ENTRY_ACTIVE){node=func_00515DD8(i);if(node){
   SyncEntry *record=(SyncEntry *)node;
   record->peerStamps[idx]=0;
   if(record->owner==idx){
    if((unsigned char)(record->attr2+0xfd)<2){
     func_00515F98(&record->owner,obj);
     if(record->holder==idx){record->holder=invalid;func_00516030(-1,i,-2);}
    }else{func_00516130(i);*p=0;}
   }else if(record->holder==idx){record->holder=invalid;func_00516030(-1,i,-2);}
  }}
 i++;p++;}while(i<ctx->entryCount); }
 i=entry->entryStart;
 if(i<entry->entryStart+entry->entryCount){int active=1;signed char *f=D_00862670+i;do{if(*f==active)*f=0;i++;f++;}while(i<entry->entryStart+entry->entryCount);}
 if(entry->start<0x200){
  unsigned k=0;
  for(;k<entry->count;){StreamRecord *n=func_00515EC8(k+entry->start);k++;if(n){if(n->state==2 && n->buffered)func_00531738(&n->base);n->state=0;}}
 }
 func_0051B9B8(obj,idx);
}
