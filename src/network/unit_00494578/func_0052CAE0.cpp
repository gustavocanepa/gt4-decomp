/* compiler: ee-gcc2.96-as2004g */
#include "datagram_socket.h"

/* Finds the peer a datagram belongs to: same address and port, and the connection's id in its low
 * ten bits. A peer that is still connecting (state 9 or 10) also serves while its id is not settled.
 * Returns 0 when there is none, or when the id is 0. */
extern "C" DatagramPeer *func_0052CAE0(DatagramSocket *socket, DatagramHeader *message, PeerAddress from, int port) {
    DatagramPeer *fallback=0;
    if (!socket) return 0;
    if (!(message->flags&0x3ff)) return 0;
    DatagramPeer *p=socket->peers;
    for (unsigned int i=0; i<socket->peerCount; i++,p++) {
        if (p->state) {
            if (isSamePeerAddress(&from,&p->address) && port == p->port) {
                int n=message->flags&0x3ff;
                unsigned short old=p->id;
                if (n == old) return p;
                if (n == p->remoteId) return p;
                if ((unsigned int)(p->state-9)<2 && (!n || !old)) fallback=p;
            }
        }
    }
    return fallback;
}
