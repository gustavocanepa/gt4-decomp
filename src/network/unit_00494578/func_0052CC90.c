#include "datagram_socket.h"

unsigned short func_00528770(const unsigned char *record);
int func_00528820(DatagramSocket *socket, DatagramPeer *peer, unsigned short sequence);

/* Queues an acknowledgement of a record's sequence number. */
int func_0052CC90(DatagramSocket *socket, DatagramPeer *peer, unsigned char *record) {
    return func_00528820(socket, peer, func_00528770(record));
}
