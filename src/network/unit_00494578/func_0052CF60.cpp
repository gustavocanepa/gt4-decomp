#include "datagram_socket.h"
#include "network_memory.h"

extern "C" void *func_005A48D8(void *, int, unsigned int);

/* Starts the socket library, allocates the send and receive buffers and opens the datagram socket on
 * the port asked for, then reads back the port and the broadcast address. Returns 0, 100 when memory
 * runs out, or the library's error; func_00528E38 releases what was made. */
extern "C" int func_0052CF60(DatagramSocket *o) {
    NetSocketOptions opt;
    PeerAddress any;
    int r = D_0064B4B0->start();
    if (r != 0) return r;
    D_0064B4B0->clear(&any);
    func_00538BF8((void **)&o->sendBuffer, 0x5aa);
    if (o->sendBuffer == 0) return 100;
    func_00538BF8((void **)&o->receiveBuffer, 0x5aa);
    if (o->receiveBuffer == 0) return 100;
    func_005A48D8(&opt, 0, sizeof(opt));
    opt.bufferSize = 0x5aa;
    opt.type = NET_SOCKET_DATAGRAM;
    r = D_0064B4B0->open(&o->socket, any.value, o->port, &opt);
    if (r != 0) return r;
    r = D_0064B4B0->localPort(o->socket, &o->port);
    if (r != 0) return r;
    return D_0064B4B0->querySecond(&o->broadcastAddress);
}
