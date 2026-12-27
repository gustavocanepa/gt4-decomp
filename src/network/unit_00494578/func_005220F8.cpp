#include "types.h"

#include "peer_message.h"

extern "C" s32 func_005220F8(NetSocket *arg0) {
    s32 r;

    r = 0;
    if (arg0 != 0) {
        r = arg0->word0;
        if (r != 0) {
            r = arg0->used;
            if (r != 0) {
                if ((u32)arg0->options.type < 4) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
