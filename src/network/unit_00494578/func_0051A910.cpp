#include "sync_entry.h"
extern "C" SyncEntry *func_00515DD8(unsigned int) throw();
extern "C" void func_00516030(int,int,unsigned int) throw();
extern "C" void *func_005A48D8(void *,int,unsigned int);
extern "C" int func_0051A910(SyncSession *self,int unused1,int unused2,void *payload) {
    unsigned short *id = (unsigned short *)payload;
 int result=-1;
 if(id) {
  SyncEntry *entry=func_00515DD8(*id);
  result=2;
  if(entry) {
   entry->holder=-1;
   if(!self->onHolder) func_00516030(-1,*id,-2);
   else {
    SyncHolderEvent m;
    func_005A48D8(&m,0,20);
    SyncSession *a=D_0064B4B4->session;
    int b=entry->holder;
    int c=*id;
    void *e=self->holderContext;
    m.session=a; m.holder=b; m.id=c; m.type=4; m.context=e;
    self->onHolder(&m);
   }
   result=2;
  }
 }
 return result;
}
