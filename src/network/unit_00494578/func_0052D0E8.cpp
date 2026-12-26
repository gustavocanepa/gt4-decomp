#include "address_session.h"
#include "datagram_socket.h"
extern "C" void func_0052D0E8(Session *session, int error, int mode, volatile PeerAddressBits bits, int port, void *context) {
    DatagramSocket *socket = (DatagramSocket *)context;
    if (socket != 0) {
        socket->requesting = 0;
#if defined(__R5900__) && defined(__GNUC__) && __GNUC__ == 2
        ((void (*)(DatagramSocket *, int, PeerAddressBits, int, void *))socket->requestDone)
            ((DatagramSocket *)socket, error, *(PeerAddressBits *)&bits, port, socket->requestContext);
#else
        PeerAddress address;
        address.value = bits;
        socket->requestDone((DatagramSocket *)socket, error, address, port, socket->requestContext);
#endif
    }
}
