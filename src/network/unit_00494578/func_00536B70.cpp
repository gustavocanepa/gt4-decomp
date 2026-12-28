#include "peer_message.h"
#include "sync_session.h"

extern "C" int func_00536B40() throw();
extern "C" void func_005325C8(int, SyncSession *, int, unsigned char *, int) throw();

/* Datagram callback that func_00532D98 installs: answers go to the last sender. */
extern "C" void func_00536B70(DatagramSocket *socket, PeerAddress from, int port, unsigned char *data, int size,
                              void *context) {
    D_0064B47C->address60 = from;
    D_0064B47C->port68 = port;
    func_005325C8(func_00536B40(), 0, 0x100, data, size);
}
