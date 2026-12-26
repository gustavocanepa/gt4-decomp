/* compiler: ee-gcc2.96-as2004 */
#include "address_session.h"
struct RequestSocket {
 NetSocket *socket; int pad4; Session *inner; char padc[0x58]; int value64;
 char pad68[12]; int state; char pad78[8]; int value80; char pad84[16];
 void (*done)(DatagramSocket *, int, PeerAddress, int, void *);
 void *context;
};
extern "C" int func_0053DFD8(Session **, NetSocket *, int);
extern "C" int func_0053F268(Session *,int);
extern "C" int func_0053EEA8(Session *,PeerAddress,int,SessionDoneCallback,void *);
extern "C" void func_0052D0E8(Session *,int,int,PeerAddressBits,int,void *);
static inline int beginAddressSession(Session *session, const PeerAddress &address, int port, SessionDoneCallback cb, void *ctx) {
#if defined(__R5900__) && defined(__GNUC__) && __GNUC__ == 2
 return ((int (*)(Session *, PeerAddressBits, int, SessionDoneCallback, void *))func_0053EEA8)
    (session,address.value,port,cb,ctx);
#else
 return func_0053EEA8(session,address,port,cb,ctx);
#endif
}
extern "C" int func_00529160(DatagramSocket *socket,DatagramRequest *in) {
 RequestSocket *p=(RequestSocket *)socket;
 if(!p) return 0xd2f2;
 void (*b)(DatagramSocket *,int,PeerAddress,int,void *)=in->done;
 if(!b) return 2;
 if(p->state) return 0xd2f4;
 void *c=in->context;
 p->done=b;
 p->context=c;
 if(!p->inner) {
  Session **inner=&p->inner;
  int r=func_0053DFD8(inner,p->socket,p->value80);
  if(r) return r;
  r=func_0053F268(*inner,p->value64);
  if(r) return r;
 }
 int r=beginAddressSession(p->inner,in->to,in->port,func_0052D0E8,p);
 if(!r) p->state=1;
 return r;
}
