/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "datagram_socket.h"
#include "network_memory.h"
struct Range { void *ptr; unsigned int size; };
struct Item { char pad0[0xC]; DatagramSocket *socket; DatagramPeer *peer; int done; int active; char data[0x1C]; int lock; int pad3C; Range range; };
struct Node { Item *item; int pad; Node *next; };
struct Obj { char pad[0x48]; Node *head; };
extern "C" void func_00576788(Obj *);
extern "C" void func_005767C0(Obj *);
extern "C" void func_00576100(int *);
extern "C" void func_00576140(int *);
extern "C" void func_0057B348(void *, void *, int, int);
extern "C" void func_0057B368(void *);
extern "C" int func_0052A270(DatagramSocket *, DatagramPeer *);
extern "C" Item *func_00503ED0(Obj *, DatagramPeer *) throw();
extern "C" void func_00503F18(Obj *, DatagramPeer *) throw();
struct ObjGuard { Obj *p; ObjGuard(Obj *q):p(q) {func_00576788(p);} ~ObjGuard(){func_005767C0(p);} };
struct Guard { int *p; void lock(int *q){p=q;func_00576100(q);} void unlock(int *q){func_00576140(q);} };
static inline void fill(Guard *guard, int *lock, void *data, void *ptr, int size) {
 guard->lock(lock);
 func_0057B348(data,ptr,1,size);
 guard->unlock(lock);
}
/* The onEvent callback that func_00503B30 installs. Event 0 gives the peer the first free item, 1 marks its
   item active, 2 to 5 release it. */
extern "C" void func_00503FD0(DatagramSocket *socket, DatagramPeer *peer, int event, int reason, void *context) {
 if (!socket) return;
 Obj *obj=(Obj *)context;
 ObjGuard outer(obj);
 Guard guard;
 Item *it; Range *range; int *lock; void *data; int one;
 switch(event) {
 case 0: {
  Node *n=obj->head;
  if(n) do {
   it=n->item;
   if(it->peer==0) {
    range=&it->range;
    if(func_00538B08(&range->ptr,it->range.size)) break;
    lock=&it->lock;
    void *ptr=range->ptr;
    int size=range->size;
    data=it->data;
    one=1;
    fill(&guard,lock,data,ptr,size);
    DatagramSocket *handle=it->socket;
    it->peer=peer;
    if(func_0052A270(handle,peer)!=0) goto fail;
    it->done=one;
    break;
   }
   n=n->next;
  } while(n);
  break;
 }
 case 1: {
  Item *r=func_00503ED0(obj,peer);
  if(r) r->active=1;
  break;
 }
 case 2: func_00503F18(obj,peer); break;
 case 3: func_00503F18(obj,peer); break;
 case 4: func_00503F18(obj,peer); break;
 fail:
  func_00538C68(&range->ptr);
  guard.lock(lock);
  func_0057B368(data);
  guard.unlock(lock);
  break;
 case 5: func_00503F18(obj,peer); break;
 }
}
