#include "datagram_socket.h"
#include "network_memory.h"
#include "session_key.h"

/* Closes a datagram socket made by func_00528BA8 and releases what it owns; part of it may be missing. */
extern "C" void func_00528E38(DatagramSocket *o) {
 unsigned i = 0;
 if (o) {
  if (o->socket) func_0052D068(o);
  SessionKeyOps **h = &D_0064B710;
  if (*h) { (*h)->removeUser(-1); (*h)->removeUsers(-1); }
  if (o->peers) {
   DatagramPeer *p = o->peers;
   while (i < o->peerCount) {
    if (p->state) {
     func_0052D4E0(&p->sendQueue);
     func_0052D4E0(&p->receiveQueue);
     p->state = 0;
    }
    i++;
    p++;
   }
   func_00538C68((void **)&o->peers);
  }
  if (o->broadcast.buffer) func_0052D4E0(&o->broadcast);
  func_0052D4E0(&o->received);
  func_00538C68((void **)&o);
 }
}
