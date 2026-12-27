#include "peer_message.h"

int func_005224D0(PeerAddressBits);
int func_005220F8(NetSocket *);
int func_00522B60(int, PeerAddress, unsigned, const void *, int, int *);
void func_005221B0(int, int, int);

int func_00520F90(NetSocket *ctx, PeerAddress id, int a2, const void *a3, int a4, int *out) {
    if (func_005224D0(id.value) != 0)
        return 2;
    *out = 0;
    if (a3 == 0)
        return 2;
    if (func_005220F8(ctx) == 0)
        return 2;
    if (ctx->options.type != 1)
        return 0xC355;
    {
        int r = func_00522B60(ctx->handle, id, a2, a3, a4, out);
        if (r != 0)
            return r;
    }
    func_005221B0(*out, 0, 0x1C);
    return 0;
}
