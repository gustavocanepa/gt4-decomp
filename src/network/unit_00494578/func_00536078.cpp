/* compiler: ee-gcc2.96-g-as2004g */
#include "peer_message.h"

struct Slot { unsigned char state; char pad1[3]; PeerAddress addr; int port; char timer[8]; unsigned int elapsed; void *callback; };
extern Slot D_00868848[];
extern "C" void func_0053A890(void *timer, unsigned int *elapsed);
extern "C" void func_00536078(PeerAddress key, int port) {
    Slot *s;
    unsigned int i;
    if (!isNullPeerAddress(&key)) {
        s = D_00868848;
        i = 0;
        do {
            if (isSamePeerAddress(&s->addr, &key)) {
                if (s->state == 2) {
                    if (((port ^ s->port) & 0xFFFF) == 0) {
                        func_0053A890(s->timer, &s->elapsed);
                        s->state = 3;
                        break;
                    }
                }
            }
            i++;
            s++;
        } while (i < 0x100);
    }
}
