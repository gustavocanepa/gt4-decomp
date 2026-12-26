#include "datagram_socket.h"

extern "C" int func_0052CC10(DatagramSocket *socket, DatagramPeer *peer);
extern "C" int func_0052CC90(DatagramSocket *socket, DatagramPeer *peer, unsigned char *record);
extern "C" int func_0052CCD0(DatagramPeer *peer, const unsigned char *record, int *discard);

/* Handles a datagram with 0x2000 set: the other end is closing the connection. A new one moves a
 * connected peer to state 4, leaves 5 and 6 alone and puts the rest in state 2; it is
 * acknowledged except in the last case. Returns 0xD2F3 for a null peer, or the callee's result. */
extern "C" int func_0052C300(DatagramSocket *socket, unsigned char *record, DatagramPeer *peer) {
    int discard = 0;
    if (peer == 0) return 0xD2F3;
    func_0052CCD0(peer, record, &discard);
    if (discard == 0) {
        int state = peer->state;
        if (state == 0xD) {
            peer->state = 4;
            return func_0052CC90(socket, peer, record);
        }
        if ((unsigned int)(state - 5) < 2) return func_0052CC90(socket, peer, record);
        peer->state = 2;
        return func_0052CC10(socket, peer);
    }
    return func_0052CC90(socket, peer, record);
}
