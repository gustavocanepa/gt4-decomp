/* compiler: ee-gcc2.9-991111 */
#include "peer_message.h"
extern "C" int func_00522568(unsigned int *address, const char *text);

/* Reads a dotted IPv4 address into the first word of *address. */
extern "C" int func_00522408(PeerAddress *address, const char *text)
{
    return func_00522568(&address->words[0], text);
}
