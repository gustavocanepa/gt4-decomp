#include "datagram_socket.h"

/* The onDatagram callback that func_00503B30 installs: only copies the sender's address. */
extern "C" void func_00504180(DatagramSocket *socket, PeerAddress from, int port, unsigned char *data,
                              int size, void *context) {
    PeerAddress local = from;
}
