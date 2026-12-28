#include "types.h"
#include "sync_entry.h"
struct Event { char value; char pad1; u16 id; char state; char pad5[11]; };
struct Frame { Event event; SyncHolderRequest req; SyncHolderEvent req2; };
extern "C" SyncEntry *func_00515DD8(u32) throw();
extern "C" void func_00516030(int,int,u32) throw();
extern "C" int func_00536568(int);
extern "C" int func_00532588(void *, int, int, int, const void *);
extern "C" void *func_005A48D8(void *,int,u32);
extern "C" int func_0051A5D0(SyncSession *obj,int unused,int handle,void *payload) {
    u16 *input = (u16 *)payload;
 Frame sp;
 SyncState **gp = &D_0064B4B4;
 if (obj != (*gp)->session) return -1;
 u32 id = *input;
 SyncEntry *entry = func_00515DD8(id);
 if (entry == 0) return -1;
 if (obj == 0) return -1;
 if (entry->owner == obj->id) {
 if (entry->holder == -1) {
  if (obj->acceptHolder == 0) {
   entry->holder = handle;
   func_00516030(handle,id,-2);
   sp.event.value = func_00536568(handle);
   sp.event.id = id;
   sp.event.state = 1;
   func_00532588(obj,-1,12,6,&sp.event);
  } else {
  SyncHolderRequest *args = &sp.req;
  func_005A48D8(args,0,16);
  SyncSession *owner = (*gp)->session;
  void *user = obj->acceptContext;
  sp.req.context = user;
  sp.req.session = owner;
  sp.req.holder = handle;
  sp.req.id = id;
  sp.event.value = func_00536568(handle);
  sp.event.id = id;
  int result = obj->acceptHolder(args);
  if (result == 1) {
   entry->holder = handle;
   if (obj->onHolder == 0) {
    func_00516030(handle,id,-2);
   } else {
    SyncHolderEvent *args2 = &sp.req2;
    func_005A48D8(args2,0,20);
    SyncSession *owner2 = (*gp)->session;
    int handle2 = entry->holder;
    void *user2 = obj->holderContext;
    sp.req2.session = owner2;
    sp.req2.holder = handle2;
    sp.req2.id = id;
    sp.req2.context = user2;
    sp.req2.type = result;
    obj->onHolder(args2);
   }
   sp.event.state = result;
   func_00532588(obj,-1,12,6,&sp.event);
  } else {
   sp.event.state = 2;
   func_00532588(obj,handle,12,6,&sp.event);
  }
  }
 } else {
  sp.event.value = func_00536568(handle);
  sp.event.id = id;
  sp.event.state = 3;
  func_00532588(obj,handle,12,6,&sp.event);
 }
 }
 return 2;
}
