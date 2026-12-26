#include "peer_message.h"

/* The onEvent callback that func_00532D98 installs: closes the peer, whatever the event. */
extern "C" void func_00536BE0(DatagramSocket *socket, DatagramPeer *peer, int event, int reason,
                              void *context) {
    DatagramOps *ops = D_0064B4BC;
    if (ops != 0) {
        ops->closePeer(socket, peer);
    }
}
