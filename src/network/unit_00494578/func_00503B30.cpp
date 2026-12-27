/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "datagram_socket.h"
struct Entry { char pad[12]; DatagramSocket *data; char rest[0x48-16]; };
struct List { char data[12]; };
struct Obj { char pad[0x30]; List lists[3]; Entry entries[32]; char pad954[4]; DatagramSocket *handle; };
extern "C" void func_00503850(void *) throw();
extern "C" void func_00576788(void *);
extern "C" void func_005767C0(void *);
extern "C" void func_0057CA70(void *);
extern "C" void func_0057CB00(void *,void *);
extern "C" void func_005A48D8(void *,int,unsigned);
extern "C" void func_00504180(DatagramSocket *, PeerAddress, int, unsigned char *, int, void *);
extern "C" void func_00503FD0(DatagramSocket *, DatagramPeer *, int, int, void *);
extern "C" void func_00503F48(DatagramSocket *, DatagramPeer *, unsigned char *, unsigned int, int, void *);
struct Guard { Obj *obj; Guard(Obj *p):obj(p) { func_00576788(p); } ~Guard() { func_005767C0(obj); } };
extern "C" void func_00503B30(Obj *self) {
 Entry *cur=self->entries;
 List *list=&self->lists[0];
 Guard guard(self);
 DatagramConfig config;
 func_005A48D8(&config,0,0x34);
 config.port=5000;config.peerCount=32;config.maxSize=0x400;config.queueSizes[0]=0x2000;config.queueSizes[1]=0x2000;config.timeout=5;
 config.onDatagram=func_00504180;config.onEvent=func_00503FD0;config.onData=func_00503F48;
 config.word18=0;config.context=self;
 func_00528BA8(&self->handle,&config);
 func_0057CA70(list);func_0057CA70(&self->lists[1]);func_0057CA70(&self->lists[2]);
 for(int i=0;i<32;i++,cur++) {
  DatagramSocket *handle=self->handle;
  func_00503850(cur);
  cur->data=handle;
  func_0057CB00(list,cur);
 }
}
