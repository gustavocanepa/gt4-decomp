/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "datagram_socket.h"

typedef int s32;
typedef unsigned int u32;
struct Ring { char p[8]; u32 f8; char pc[8]; u32 f14; };
struct Obj { char p[0x1C]; Ring r; char p2[0x38 - 0x1C - sizeof(Ring)]; char g[4]; };
extern "C" Obj *func_00503ED0(void *, DatagramPeer *);
extern "C" void func_00576100(void *);
extern "C" void func_00576140(void *);
extern "C" u32 func_0057B500(Ring *, unsigned char *, u32);
struct Guard {
    void *p;
    Guard(void *q) : p(q) { func_00576100(q); }
    ~Guard() { func_00576140(p); }
};
/* The onData callback that func_00503B30 installs: appends the message to the peer's ring when it fits. */
extern "C" void func_00503F48(DatagramSocket *socket, DatagramPeer *peer, unsigned char *data,
                              unsigned int size, int word80, void *context) {
    Obj *o = func_00503ED0(context, peer);
    if (o != 0) {
        Ring *r = &o->r;
        if (size < r->f14 - r->f8) {
            Guard g(o->g);
            func_0057B500(r, data, size);
        }
    }
}
