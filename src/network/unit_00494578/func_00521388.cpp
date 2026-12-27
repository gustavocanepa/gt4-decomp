#include "peer_message.h"

extern "C" int func_005220F8(NetSocket *socket);
extern "C" int func_005221B0(int sent, int received, int overhead);
extern "C" int func_00522F18(int handle, PeerAddress *from, int *port, void *data, unsigned int size, unsigned int *received);

/* Receives up to `size` bytes and the sender's address through a datagram socket. Returns 0, 2 for a
 * bad argument, 0xC355 when it is not a datagram socket, or the error of the receive. */
extern "C" int func_00521388(NetSocket *socket, PeerAddress *from, int *port, void *data, int size, unsigned int *received) {
    if (received == 0) return 2;
    *received = 0;
    if (data == 0) return 2;
    if (func_005220F8(socket) == 0) return 2;
    if (socket->options.type != 1) return 0xC355;
    int r = func_00522F18(socket->handle, from, port, data, size, received);
    if (r != 0) return r;
    func_005221B0(0, *received, 0x1C);
    return 0;
}
