#include "peer_message.h"

extern "C" int func_005220F8(NetSocket *);
extern "C" int func_00521688(NetSocket *self, int *out) {
    *out = 0;
    if (func_005220F8(self) == 0) return 2;
    *out = self->port;
    return 0;
}
