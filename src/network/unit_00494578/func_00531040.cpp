/* compiler: ee-gcc2.96-as2004 */
#include "peer_message.h"

struct State { int x; PeerAddress p; };
static inline PeerAddress *member(State *s) { return &s->p; }
extern State D_00868698;
extern "C" int func_00531040(PeerAddress *p) {
    PeerAddress *q = member(&D_00868698);
    *p = *q;
    if (isNullPeerAddress(p)) {
        func_00530F98(p);
        *q = *p;
    }
    return 0;
}
