#include "peer_message.h"

extern "C" int func_00535780(unsigned int);
extern "C" int func_00536CF8(void);
extern "C" int func_00536D38(void);
extern "C" int func_0052F688(Ipv4Octets *out) {
    PeerAddress address;
    int r = func_00535780(func_00536CF8());
    if (r == 0) {
        int value = func_00531C78(&address);
        *out = address.ipv4;
        int status = func_00535780(func_00536D38());
        r = status == 0 ? value : status;
    }
    return r;
}
