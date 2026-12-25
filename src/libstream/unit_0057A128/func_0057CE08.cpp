#include "types.h"

struct Range { int cur, min, max; bool repeat, outside; };

extern "C" void func_0057CD48(Range *r);

extern "C" void func_0057CE08(Range *arg0, s32 arg1) {
    s32 next = arg1 - 1;
    s32 lt;

    arg0->max = arg1;
    lt = arg0->min < arg1;
    if (lt == 0) {
        arg0->min = next;
    }
    func_0057CD48(arg0);
}
