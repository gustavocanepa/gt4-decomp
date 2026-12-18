#include "types.h"

struct Buf00109C40 {
    s32 unk0;
    char pad4[0xC];
};

extern "C" void mNetwork__initHandleFromCast(struct Buf00109C40 *arg0);
extern "C" void online__passAddress0x645440AsArg0_001F1010(s32 arg0);
extern "C" void mNetworkHandle__destroy(struct Buf00109C40 *arg0, s32 arg1);

extern "C" void MNetwork__terminateNetwork(void) {
    struct Buf00109C40 buf;

    mNetwork__initHandleFromCast(&buf);
    online__passAddress0x645440AsArg0_001F1010(buf.unk0);
    mNetworkHandle__destroy(&buf, 2);
}
