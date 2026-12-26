#include "peer_message.h"

/* The onData callback that func_00532D98 installs: closes the peer, whatever it sent. */
extern "C" void func_00536C10(DatagramSocket *socket, DatagramPeer *peer, unsigned char *data,
                              unsigned short size, int word80, void *context) {
    DatagramOps *ops = D_0064B4BC;
    if (ops != 0) {
        ops->closePeer(socket, peer);
    }
}
