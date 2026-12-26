#include "address_session.h"
struct RequestSocket { char pad0[0x74]; int state; char pad78[0x1C];
 void (*cb)(DatagramSocket *, int, PeerAddress, int, void *); void *user; };
extern "C" void func_0052D0E8(Session *session, int error, int mode, volatile PeerAddressBits bits, int port, void *context) {
    RequestSocket *socket = (RequestSocket *)context;
    if (socket != 0) {
        socket->state = 0;
#if defined(__R5900__) && defined(__GNUC__) && __GNUC__ == 2
        ((void (*)(DatagramSocket *, int, PeerAddressBits, int, void *))socket->cb)
            ((DatagramSocket *)socket, error, *(PeerAddressBits *)&bits, port, socket->user);
#else
        PeerAddress address;
        address.value = bits;
        socket->cb((DatagramSocket *)socket, error, address, port, socket->user);
#endif
    }
}
