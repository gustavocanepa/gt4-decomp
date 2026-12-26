#include "peer_message.h"
extern int func_005224B0(void *address);

/* Clears an 8-byte address. */
void func_00522348(PeerAddress *address)
{
    func_005224B0(address);
}
