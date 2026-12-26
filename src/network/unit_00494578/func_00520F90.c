#include "peer_message.h"

int func_005224D0(PeerAddress address);
int func_005220F8(NetSocket *socket);
int func_00522B60(int handle, PeerAddress to, int port, const void *data, int size, int *sent);
void func_005221B0(int sent, int received, int overhead);

/* Sends `size` bytes to an address through a datagram socket. Returns 0, 2 for a bad argument, 0xC355
 * when it is not a datagram socket, or the error of the send. */
int func_00520F90(NetSocket *socket, PeerAddress to, int port, const void *data, int size, int *sent) {
    if (func_005224D0(to) != 0)
        return 2;
    *sent = 0;
    if (data == 0)
        return 2;
    if (func_005220F8(socket) == 0)
        return 2;
    if (socket->type != 1)
        return 0xC355;
    {
        int r = func_00522B60(socket->handle, to, port, data, size, sent);
        if (r != 0)
            return r;
    }
    func_005221B0(*sent, 0, 0x1C);
    return 0;
}
