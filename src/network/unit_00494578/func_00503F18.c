/* compiler: ee-gcc2.96-nsa-nosib */
#include "datagram_socket.h"

void func_00503CC8(void *owner, void *item);
void *func_00503ED0(void *owner, DatagramPeer *peer);

/* Releases the item that has `peer`, if any. */
void func_00503F18(void *owner, DatagramPeer *peer) {
    func_00503CC8(owner, func_00503ED0(owner, peer));
}
