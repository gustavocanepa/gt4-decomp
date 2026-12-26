#include "datagram_socket.h"

void func_0052D550(MessageQueue *queue);

/* Moves a peer to state 2 and empties its queues, unless it is in state 5.
 * Returns 0, or 0xD2F3 for a null peer. */
int func_0052C3D8(DatagramPeer *peer) {
    int result = 0xD2F3;
    if (peer != 0) {
        if (peer->state != 5) {
            peer->state = 2;
            func_0052D550(&peer->sendQueue);
            func_0052D550(&peer->receiveQueue);
        }
        result = 0;
    }
    return result;
}
