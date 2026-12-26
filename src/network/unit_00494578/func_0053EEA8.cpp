#include "address_session.h"
extern "C" void func_0053DD38(Session *, int, int);
extern "C" int func_0053E118(Session *, unsigned, RequestCallback) throw();
/* The matched EE source uses the word representation of these two
 * pointers. Preserve that real 32-bit storage convention only on EE;
 * the portable path uses the typed Session and SessionOwner fields. */
#if defined(__R5900__) && defined(__GNUC__) && __GNUC__ == 2
struct InnerWords { char pad0[0xC]; int flag; char pad10[0x2078-0x10]; unsigned callback; };
struct SessionWords { char pad0[0x1C]; PeerAddress pair; int number; char pad28[0x3C-0x28];
 int state; int spare; InnerWords *inner; int spare48; unsigned context; };
extern "C" int func_0053EEA8(Session *session, PeerAddress p, int n,
                              SessionDoneCallback done, void *context) {
 SessionWords *o=(SessionWords *)session;
 if (!o) return 2;
 if (o->state) return 0xD6DA;
 if (func_0053EF68(session)) return 0x64;
 int r = func_0053E118(session, 0x1000, func_0053DD38);
 if (r == 0) {
  o->number = n;
  InnerWords *q = o->inner;
  o->pair = p;
  q->flag = 1;
  q->callback = (unsigned)done;
  o->context = (unsigned)context;
 }
 return r;
}
#else
extern "C" int func_0053EEA8(Session *session, PeerAddress server, int port,
                              SessionDoneCallback done, void *context) {
 if (!session) return 2;
 if (session->state != SESSION_IDLE) return 0xD6DA;
 if (func_0053EF68(session)) return 0x64;
 int r = func_0053E118(session, 0x1000, func_0053DD38);
 if (r == 0) {
  session->serverPort = port;
  SessionOwner *owner = session->owner;
  session->server = server;
  owner->step = 1;
  owner->done = done;
  session->context = context;
 }
 return r;
}
#endif
