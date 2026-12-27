#include "datagram_socket.h"
#include "network_memory.h"

extern "C" int func_0053E0B8(Session *);

/* Closes the socket, frees its two buffers and its session, and undoes the start of func_0052CF60. */
extern "C" int func_0052D068(DatagramSocket *o) {
    D_0064B4B0->release(o->socket);
    func_00538C68((void **)&o->sendBuffer);
    func_00538C68((void **)&o->receiveBuffer);
    Session *p = o->session;
    if (p) {
        func_0053E0B8(p);
        o->session = 0;
    }
    D_0064B4B0->stop();
    return 0;
}
