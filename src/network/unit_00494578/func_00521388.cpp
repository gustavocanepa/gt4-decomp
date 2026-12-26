#include "types.h"
#include "peer_message.h"
extern "C" s32 func_005220F8(NetSocket *);
extern "C" s32 func_005221B0(s32, s32, s32);
extern "C" s32 func_00522F18(s32, unsigned *, s32 *, void *, u32, unsigned *);
extern "C" s32 func_00521388(NetSocket *arg0, PeerAddress *a1, s32 *a2, void *buf, u32 size, unsigned *recv) {
    if (recv == 0) return 2;
    *recv = 0;
    if (buf == 0) return 2;
    if (func_005220F8(arg0) == 0) return 2;
    if (arg0->type != 1) return 0xC355;
    s32 r = func_00522F18(arg0->handle, &a1->words[0], a2, buf, size, recv);
    if (r != 0) return r;
    func_005221B0(0, *recv, 0x1C);
    return 0;
}
