/* compiler: ee-gcc2.96-exceptions-as2004 */
#include "peer_message.h"

extern char D_00868698[];
extern "C" int func_00535780(unsigned int);
extern "C" int func_00530F98(PeerAddress *out) {
    char *v = D_00868698;
    PeerAddress *src = (PeerAddress *)(v + 0x14);
    *out = *src;
    if (isNullPeerAddress(out)) {
        int r = func_00535780(D_0064B4B0->queryFirst(out));
        if (r != 0) return r;
        *src = *out;
    }
    return 0;
}
