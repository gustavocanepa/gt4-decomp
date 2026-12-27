#include "peer_message.h"

/* The 64-bit register view of a PeerAddress, by value. */
struct Address { long value; };
extern "C" void func_00520D58(NetSocketOptions *) throw();
extern "C" NetSocket *func_00522098();
extern "C" void func_005220D8(NetSocket *);
extern "C" int func_00522718(int *, Address, int *, NetSocketOptions *, int *);

/* Makes a socket record, opens it and stores it in *out. Null options are all zero. Returns 0, 3 when
 * the record cannot be allocated, or the error of func_00522718. */
extern "C" int func_00520D88(NetSocket **out, PeerAddressBits address, int port, NetSocketOptions *options) {
 *out=0;
 Address saved;
 saved.value=address;
 NetSocket *o=func_00522098();
 if(!o) return 3;
 NetSocketOptions *d=&o->options;
 if(options) *d=*options;
 else func_00520D58(d);
 o->port=port;
 int r=func_00522718(&o->handle,saved,&o->port,d,&o->word1C);
 if(r) {func_005220D8(o); return r;}
 *out=o;
 o->used=1;
 return r;
}
