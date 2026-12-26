#include "datagram_socket.h"

extern "C" int func_0057F188(const void *, const void *, unsigned int);

/* Judges a message without a body. Returns 0 when its first word is 0 and the peer is connected
 * (state 13), 0xD2F4 when only the word is wrong, 0xD2F5 when the peer is not connected and 0xD2F3
 * for a null peer. */
extern "C" int func_0052C428(DatagramSocket *socket, DatagramHeader *message, DatagramPeer *peer) {
    int r = 0;
    short zero;
    if (peer == 0) {
        return 0xD2F3;
    }
    zero = 0;
    if (func_0057F188(&zero, message, 2) != 0 || peer->state != 0xD) {
        r = 0xD2F4;
        if (peer->state != 0xD) {
            r = 0xD2F5;
        }
    }
    return r;
}
