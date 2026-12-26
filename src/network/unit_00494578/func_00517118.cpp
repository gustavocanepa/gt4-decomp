struct Context { char pad[0x104]; int id; };
#include "stream_record.h"
extern "C" Context *D_00854150;
extern "C" StreamRecord *func_00515EC8(unsigned int) throw();
extern "C" int func_00517118(unsigned int index) {
    if (index >= 0x200) return 0x17;
    Context *ctx = D_00854150;
    if (!ctx) return 9;
    StreamRecord *p = func_00515EC8(index);
    int r = 9;
    if (!p) return r;
    if (p->sender != (unsigned)ctx->id) return r;
    r = 0;
    p->closing = 1;
    return r;
}
