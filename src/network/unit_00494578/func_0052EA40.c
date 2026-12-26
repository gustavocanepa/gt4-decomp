/* compiler: ee-gcc2.96-as2004g */
#include "peer_message.h"

int func_00536CF8(void);
int func_00536D38(void);
int func_00535780(unsigned int);

int func_0052EA40(signed char type, Ipv4Octets *addr, int a2, int a3, int a4, void *a5) {
    PeerAddress to;
    int r;
    int res;
    r = func_00535780(func_00536CF8());
    if (r != 0)
        return r;
    to.ipv4 = *addr;
    res = func_00531F40(type, to, a2, a3, a4, a5);
    r = func_00535780(func_00536D38());
    return r == 0 ? res : r;
}
