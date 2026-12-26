/* compiler: ee-gcc2.96-as2004 */
#include "address_session.h"
#include "datagram_socket.h"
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
 DatagramSocket *p=socket;
 if(!p) return 0xd2f2;
 void (*b)(DatagramSocket *,int,PeerAddress,int,void *)=in->done;
 if(!b) return 2;
 if(p->requesting) return 0xd2f4;
 void *c=in->context;
 p->requestDone=b;
 p->requestContext=c;
 if(!p->session) {
  Session **inner=&p->session;
  int r=func_0053DFD8(inner,p->socket,p->port);
  if(r) return r;
  r=func_0053F268(*inner,p->word64);
  if(r) return r;
 }
 int r=beginAddressSession(p->session,in->to,in->port,func_0052D0E8,p);
 if(!r) p->requesting=1;
 return r;
}
