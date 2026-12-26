#include "peer_message.h"

/* Copies the settings' address at 0x60 to *out; returns 0x17 when out is null, else 0. */
extern "C" int func_00531C78(PeerAddress *out) {
    if (!out)
        return 0x17;
    *out = D_0064B47C->address60;
    return 0;
}
