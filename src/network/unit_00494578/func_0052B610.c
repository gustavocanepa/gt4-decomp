#include "datagram_socket.h"

/* Receives every waiting datagram into the socket's buffer and handles each. Always returns 0. */
int func_0052B610(DatagramSocket *socket)
{
    PeerAddress from;
    int port;
    /* The original stores this zero; the loop stores it again before anything reads it. */
    unsigned int received = 0;

    do {
        received = 0;
        if (D_0064B4B0->receiveFrom(socket->socket, &from, &port, socket->receiveBuffer, 0x5AA, &received) == 0) {
            if (received == 0) break;
            if (received >= 2) func_0052B6A0(socket, from, port, received);
        }
    } while (received != 0);
    return 0;
}
