#include "types.h"
#include "stream_record.h"
extern "C" StreamRecord *func_00515EE8(unsigned int);
extern "C" s32 func_005385B0(void *, unsigned *);
extern "C" s32 func_00518620(s32 *out, s32 a1) {
    unsigned local = 0;
    if (out == 0) return 0x17;
    *out = 0;
    StreamRecord *p = func_00515EE8(a1);
    if (p == 0) return 0x17;
    if (p->state != 2) return 9;
    if (p->closing != 0) return 9;
    if (&p->stream == 0) return 9;
    s32 r = func_005385B0(&p->stream, &local);
    if (r == 0) {
        *out = local;
        return r;
    }
    return 9;
}
