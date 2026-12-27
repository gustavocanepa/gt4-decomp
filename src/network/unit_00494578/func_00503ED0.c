/* compiler: ee-gcc2.96-nosib */
#include "datagram_socket.h"

/* The list's item whose word at +0x10 is `peer`, or 0. */
void *func_005038F0(void *list, DatagramPeer *peer);

/* Finds the item that has `peer` in the owner's second or third list. */
void *func_00503ED0(void *owner, DatagramPeer *peer) {
    void *item = func_005038F0((char *)owner + 0x3C, peer);
    if (item == 0) {
        item = func_005038F0((char *)owner + 0x48, peer);
    }
    return item;
}
