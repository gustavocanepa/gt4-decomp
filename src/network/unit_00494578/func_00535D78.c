#include "peer_message.h"

struct O { char pad[0x10c]; PeerAddress m10c; };
PeerAddress func_00535D78(struct O *o) {
    PeerAddress r;
    D_0064B4B0->clear(&r);
    if (o) r = o->m10c;
    return r;
}
